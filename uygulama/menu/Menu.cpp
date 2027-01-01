// KareKat'ın oyun içi menüsü. OptiScaler'ın eklenti arayüzünü kullanır (optiscaler_plugin.h, MIT): menüde "KareKat" sayfası.
// Çarpan ve ham kare sınırı OptiScaler'ın ayar belleğinden, model ve DLSS 5 MFG-Unlocker'ın izlediği dosyadan değişir.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "optiscaler_plugin.h"

static const OptiPluginApi* api; static OptiPlugin* self; static HMODULE me;
static wchar_t Game[MAX_PATH * 2], Ini[MAX_PATH * 2], Control[MAX_PATH * 2], Status[MAX_PATH * 2], Exe[MAX_PATH];

// ---------------------------------------------------------------- OptiScaler'ın bellekteki ayarları

struct Img { uint8_t* base; uint8_t* text; size_t size, all; };
static Img img; static uint8_t** cfgPtr; static int32_t* firstTab;
static int offFg = -1, offNv = -1, offXe = -1, offLim = -1, offOver = -1, offRatio = -1, offPre = -1, offShow = -1, offKey = -1; static bool live, raw, thru;      // thru: kareyi oyunun kendi DLSS Kare Üretimi yapar, OptiScaler yalnızca çarpanını değiştirir

static bool Image(void* any)
{
    HMODULE m; if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCWSTR)any, &m)) return false;
    img.base = (uint8_t*)m; auto nt = (IMAGE_NT_HEADERS*)(img.base + ((IMAGE_DOS_HEADER*)img.base)->e_lfanew); img.all = nt->OptionalHeader.SizeOfImage; auto s = IMAGE_FIRST_SECTION(nt);
    if (memcmp(s->Name, ".text", 5)) return false; img.text = img.base + s->VirtualAddress; img.size = s->Misc.VirtualSize; return true;
}
static int32_t I32(const uint8_t* p) { int32_t v; memcpy(&v, p, 4); return v; }
static bool In(const uint8_t* p, size_t n = 1) { return p >= img.base && p + n <= img.base + img.all; }
static bool Text(const uint8_t* p, const char* s) { size_t n = strlen(s) + 1; return In(p, n) && !memcmp(p, s, n); }
// readX("Bölüm", "Anahtar") çağrısının sonucu hangi alana yazılıyor? Anahtar, bölüm, sonra "lea rcx, [rsi + alan]". Tek yerde bulunmazsa -1.
static int Field(const char* sec, const char* key)
{
    int got = -1, n = 0; auto b = img.text; size_t end = img.size - 0x100;
    for (size_t i = 0; i < end; i++)
    {
        if (b[i] != 0x48 || b[i + 1] != 0x8D || b[i + 2] != 0x15 || !Text(b + i + 7 + I32(b + i + 3), key)) continue;
        for (size_t j = i + 7; j < i + 0x40; j++) if (b[j] == 0x48 && b[j + 1] == 0x8D && b[j + 2] == 0x15)
        {
            if (Text(b + j + 7 + I32(b + j + 3), sec)) for (size_t k = j + 7; k < j + 0x90; k++) if (b[k] == 0x48 && b[k + 1] == 0x8D && b[k + 2] == 0x8E) { got = I32(b + k + 3); n++; break; }
            break;
        }
    }
    return n == 1 && got > 0 && got < 0x8000 ? got : -1;
}
static uint8_t* Only(const char* hex)      // desenin tek yeri; yoksa ya da birden çoksa null
{
    int v[64], n = 0; for (auto p = hex; *p && n < 64; p += p[2] ? 3 : 2) v[n++] = p[0] == '?' ? -1 : (int)strtol(p, 0, 16);
    uint8_t* at = 0; for (size_t i = 0; i + n < img.size; i++) { int k = 0; while (k < n && (v[k] < 0 || img.text[i + k] == v[k])) k++; if (k == n) { if (at) return 0; at = img.text + i; } } return at;
}
static void Locate()
{
    if (!Image((void*)api->RegisterTab)) return;
    auto s = Only("?? ?? ?? E8 ?? ?? ?? ?? 0F 57 F6 0F 2F C6 0F 86"); if (!s) return;
    raw = s[0] == 0x31 && s[1] == 0xF6 && s[2] == 0x90;      // KareKat'ın ham kareyi sayan kopyası
    auto f = s + 8 + I32(s + 4); int lim = -1; uint8_t** cfg = 0; if (!In(f, 0x100)) return;
    for (int i = 0; i < 0x90; i++) { if (!cfg && f[i] == 0x48 && f[i + 1] == 0x8B && f[i + 2] == 0x05 && f[i + 7] == 0x48 && f[i + 8] == 0x85 && f[i + 9] == 0xC0) cfg = (uint8_t**)(f + i + 7 + I32(f + i + 3)); if (cfg && f[i] == 0x80 && f[i + 1] == 0xB8 && f[i + 6] == 0) { lim = I32(f + i + 2) - 4; break; } }
    if (!cfg || !In((uint8_t*)cfg, 8)) return;
    offLim = Field("Framerate", "FramerateLimit"); if (offLim < 0 || offLim != lim) { offLim = -1; return; }      // iki ayrı yoldan aynı alan çıkmalı
    offFg = Field("FrameGen", "Enabled"); offNv = Field("DLSSG", "InterpolationCount"); offXe = Field("XeFG", "InterpolationCount"); offRatio = Field("DLSSG", "OverrideInterpolationCount"); offShow = Field("Menu", "ShowFps"); offKey = Field("Menu", "ShortcutKey"); offOver = Field("DLSS", "RenderPresetOverride"); if (offOver > 0) offPre = (offOver + 6 + 3) & ~3; cfgPtr = cfg;
    // Menü açılınca hangi sayfa gelsin: "mov r8d, [seçili]" ve hemen ardından "lea rax, [seçili]"
    int32_t* tab = 0; int n = 0; auto b = img.text;
    for (size_t i = 0; i + 0x40 < img.size; i++) if (b[i] == 0x44 && b[i + 1] == 0x8B && b[i + 2] == 0x05) { auto t = b + i + 7 + I32(b + i + 3); for (int k = 7; k < 0x20; k++) if (b[i + k] == 0x48 && b[i + k + 1] == 0x8D && b[i + k + 2] == 0x05 && b + i + k + 7 + I32(b + i + k + 3) == t) { bool plug = false; for (int q = 0; q < 0x900 && i + q + 7 < img.size; q++) if (b[i + q] == 0x48 && b[i + q + 1] == 0x8D && (b[i + q + 2] & 0xC7) == 0x05 && Text(b + i + q + 7 + I32(b + i + q + 3), "PLUGINS")) { plug = true; break; } if (plug && In(t, 4)) { tab = (int32_t*)t; n++; } break; } }
    if (n == 1 && *tab == 0) firstTab = tab;
}
static uint8_t* Cfg() { return cfgPtr ? *cfgPtr : 0; }
static bool Has(int o, int has) { return Cfg()[o + has] != 0; }
static int GetI(int o) { auto c = Cfg() + o; return I32(c[4] ? c : c + 8); }
static float GetF(int o) { auto c = Cfg() + o; float v; memcpy(&v, c[4] ? c : c + 8, 4); return v; }
static bool GetB(int o) { auto c = Cfg() + o; return c[1] ? c[0] : c[2]; }
static void Set4(int o, const void* v) { auto c = Cfg() + o; c[20] = 0; memcpy(c, v, 4); c[4] = 1; }
// Geçici değer: OptiScaler onu kullanır ama ayar dosyasına yazmaz. Kalan alanlar: 12 dosyaya yazılacak değer, 16 var mı, 20 geçici mi.
static void SetTemp(int o, const void* v) { auto c = Cfg() + o; if (!c[20]) { memcpy(c + 12, c, 4); c[16] = c[4]; } c[20] = 1; memcpy(c, v, 4); c[4] = 1; }
static float Chosen(int o) { auto c = Cfg() + o; if (!c[20]) return GetF(o); float v = 0; if (c[16]) memcpy(&v, c + 12, 4); return v; }
static void SetB(int o, bool v) { auto c = Cfg() + o; c[5] = 0; c[0] = v; c[1] = 1; }
static void Drop(int o) { auto c = Cfg() + o; c[5] = 0; c[1] = 0; }

// ---------------------------------------------------------------- dosyalar

static char* Load(const wchar_t* f, DWORD max = 1 << 20)
{
    HANDLE h = CreateFileW(f, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, 0, OPEN_EXISTING, 0, 0); if (h == INVALID_HANDLE_VALUE) return 0;
    DWORD n = GetFileSize(h, 0), r = 0; char* b = n < max ? (char*)malloc(n + 1) : 0; if (b && ReadFile(h, b, n, &r, 0)) b[r] = 0; else { free(b); b = 0; } CloseHandle(h); return b;
}
// MFG-Unlocker'ın durumu saniyede bir bellekten okunur, dosyası 30 saniyede bir yazılır. Bellek yoksa dosya.
static char* LoadStatus()
{
    FILETIME c, x, k, u; if (!GetProcessTimes(GetCurrentProcess(), &c, &x, &k, &u)) return Load(Status);
    unsigned long long birth = ((unsigned long long)c.dwHighDateTime << 32) | c.dwLowDateTime, h = 14695981039346656037ull; for (auto p = Status; *p; p++) { wchar_t w = *p == L'/' ? L'\\' : *p >= L'A' && *p <= L'Z' ? *p + 32 : *p; h ^= w; h *= 1099511628211ull; }
    wchar_t name[128]; swprintf(name, 128, L"Local\\RTXMFG-Status-%lu-%016llX-%016llX", GetCurrentProcessId(), birth, h); HANDLE m = OpenFileMappingW(FILE_MAP_READ, FALSE, name); char* b = 0; if (!m) return Load(Status);
    auto v = (const uint8_t*)MapViewOfFile(m, FILE_MAP_READ, 0, 0, 0);
    if (v) { for (int i = 0; i < 4 && !b; i++) { DWORD n = *(volatile DWORD*)(v + 16); if (*(volatile DWORD*)v == 0x5354464D && n > 0 && n <= 1u << 20) { b = (char*)malloc(n + 1); memcpy(b, v + 20, n); b[n] = 0; if (*(volatile DWORD*)v != 0x5354464D || *(volatile DWORD*)(v + 16) != n) { free(b); b = 0; } } if (!b) Sleep(1); } UnmapViewOfFile(v); }
    CloseHandle(m); return b ? b : Load(Status);
}
// Dosyayı yerinde değiştirir: başkası açık tutarken de olur. Tek seferde yazılır, kısalan yazı boşlukla doldurulur; okuyan yarım dosya görmez.
static bool Over(const wchar_t* f, const char* s)
{
    HANDLE h = CreateFileW(f, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, 0, OPEN_EXISTING, 0, 0); if (h == INVALID_HANDLE_VALUE) return false;
    DWORD w = 0, n = (DWORD)strlen(s), was = GetFileSize(h, 0), all = was != INVALID_FILE_SIZE && was > n && was < (1 << 20) ? was : n; char* b = (char*)malloc(all); memcpy(b, s, n); memset(b + n, ' ', all - n); bool ok = WriteFile(h, b, all, &w, 0) && w == all; free(b); CloseHandle(h); return ok;
}
static HANDLE grip = INVALID_HANDLE_VALUE;      // Control'ü açık tutar (Hold)
static bool Save(const wchar_t* f, const char* s)
{
    if (f == Control && grip != INVALID_HANDLE_VALUE && Over(f, s)) return true;
    wchar_t t[MAX_PATH * 2 + 16]; swprintf(t, MAX_PATH * 2 + 16, L"%ls.karekat", f); HANDLE h = CreateFileW(t, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, 0, 0); if (h == INVALID_HANDLE_VALUE) return false;
    DWORD w = 0, n = (DWORD)strlen(s); bool ok = WriteFile(h, s, n, &w, 0) && w == n; CloseHandle(h);
    if (ok) { ok = false; for (int i = 0; i < 5 && !ok; i++) { ok = MoveFileExW(t, f, MOVEFILE_REPLACE_EXISTING) != 0; if (!ok) Sleep(4); } } if (!ok) DeleteFileW(t); return ok || (f == Control && Over(f, s));
}
// Düz JSON: en üstteki tek değer
static char* Find(char* j, const char* key, size_t* len)
{
    char k[96]; snprintf(k, sizeof k, "\"%s\"", key); size_t n = strlen(k);
    for (char* p = j; (p = strstr(p, k)); p += n) { char* q = p + n; while (*q == ' ' || *q == '\t' || *q == '\r' || *q == '\n') q++; if (*q != ':') continue; q++; while (*q == ' ' || *q == '\t' || *q == '\r' || *q == '\n') q++; char* e = q; if (*e == '"') { e++; while (*e && *e != '"') e++; if (*e) e++; } else while (*e && *e != ',' && *e != '}' && *e != '\n' && *e != '\r') e++; *len = e - q; return q; } return 0;
}
static double Num(char* j, const char* key, double none) { size_t n; char* p = j ? Find(j, key, &n) : 0; if (!p) return none; if (*p == 't') return 1; if (*p == 'f' || *p == 'n') return 0; return strtod(p, 0); }
static bool Put(const char* key, const char* value)
{
    char* j = Load(Control); if (!j) return false; size_t n, all = strlen(j); char* p = Find(j, key, &n); char* o = (char*)malloc(all + strlen(key) + strlen(value) + 16); bool ok = false;
    if (p) { size_t a = p - j; memcpy(o, j, a); strcpy(o + a, value); strcat(o, p + n); ok = true; }
    else { char* e = strrchr(j, '}'); if (e) { char* q = e; while (q > j && (q[-1] == ' ' || q[-1] == '\n' || q[-1] == '\r' || q[-1] == '\t')) q--; size_t a = q - j; memcpy(o, j, a); sprintf(o + a, "%s\"%s\":%s%s", q > j && q[-1] == '{' ? "" : ",", key, value, q); ok = true; } }
    if (ok) ok = Save(Control, o); free(o); free(j); return ok;
}
static void PutF(const char* key, double v) { char s[32]; snprintf(s, sizeof s, "%.2f", v); Put(key, s); }
// Rockstar başlatıcısı oyun açıldıktan birkaç saniye sonra klasörde duran bütün dosyaları kilitler, sonradan oluşanlar serbesttir. Kilitliyse seçimler Rest dosyasına yazılır, oyun kapanınca KareKat asıl dosyaya işler.
static volatile bool shut; static bool moved; static wchar_t Rest[MAX_PATH * 2 + 48];
static bool Locked(const wchar_t* f)
{
    HANDLE h = CreateFileW(f, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, 0, OPEN_EXISTING, 0, 0); if (h != INVALID_HANDLE_VALUE) { CloseHandle(h); return false; }
    DWORD e = GetLastError(); return e == ERROR_SHARING_VIOLATION || e == ERROR_ACCESS_DENIED;
}
static void IniSet(const wchar_t* sec, const wchar_t* key, const wchar_t* v)
{
    if (!shut && Locked(Ini)) shut = true;
    if (!shut) { WritePrivateProfileStringW(sec, key, v, Ini); return; }
    wchar_t w[256]; swprintf(w, 256, L"%ls\t%ls\t%ls\n", sec, key, v); char s[256]; int n = 0; for (; w[n] && n < 255; n++) s[n] = (char)w[n]; HANDLE h = CreateFileW(Rest, FILE_APPEND_DATA, FILE_SHARE_READ, 0, OPEN_ALWAYS, 0, 0); if (h == INVALID_HANDLE_VALUE) return; DWORD d; WriteFile(h, s, n, &d, 0); CloseHandle(h);
}
// Kilitliyken yapılan seçim ayrı dosyada durur: okurken o geçerlidir, yoksa menü seçilenin yerine eskisini gösterir.
static void IniGet(const wchar_t* sec, const wchar_t* key, wchar_t* v, int n)
{
    GetPrivateProfileStringW(sec, key, L"auto", v, n, Ini); char* b = shut ? Load(Rest) : 0;
    if (b) { char k[128]; int len = snprintf(k, sizeof k, "%ls\t%ls\t", sec, key); for (char* p = b; p && *p; ) { char* e = strchr(p, '\n'); if (e && !strncmp(p, k, len)) { int i = 0; for (char* q = p + len; q < e && i < n - 1; q++) v[i++] = (wchar_t)(unsigned char)*q; v[i] = 0; } p = e ? e + 1 : 0; } free(b); } CharLowerW(v);
}

// ---------------------------------------------------------------- durum

static int fgOut, fgIn;                 // 0 yok, 1 fsrfg, 2 dlssg, 3 xefg / 1 oyunun DLSS-G'si
static bool nr, control, runs; static int runN, fgLive = -1; static DWORD readAt; static double fpsReal, fpsShown;
static bool d5, half, calm, ever; static int d5Scale = 100; static int d5Model, fgModel, sr; static int d5State = -1; static double d5Ms; static float d5All, d5Detail, d5Tone, d5Face; static bool same; static int later;      // later: yeniden açınca geçerli olacak seçim var
static bool liveModel = true; static char said[160]; static DWORD saidAt;
static void Say(const char* s) { snprintf(said, sizeof said, "%s", s); saidAt = GetTickCount(); }

static bool there(const wchar_t* n) { wchar_t f[MAX_PATH * 2 + 64]; swprintf(f, MAX_PATH * 2 + 64, L"%ls\\%ls", Game, n); return GetFileAttributesW(f) != INVALID_FILE_ATTRIBUTES; }
static void Read(bool force)
{
    if (!force && GetTickCount() - readAt < 700) return; readAt = GetTickCount();
    char* j = Load(Control); control = j != 0; if (j) { d5 = Num(j, "dlss5", 0) != 0; half = Num(j, "dlss5Boost", 0) != 0; calm = !half && Num(j, "dlss5ResolutionScaleAuto", 1) == 0; d5Scale = (int)Num(j, "dlss5ResolutionScale", 100); d5Model = (int)Num(j, "dlss5Model", 0); fgModel = (int)Num(j, "dlssgPreset", 1); d5All = (float)Num(j, "dlss5OverallIntensity", 1) * 100; d5Detail = (float)Num(j, "dlss5StructureIntensity", 1) * 100; d5Tone = (float)Num(j, "dlss5ToneIntensity", 1) * 100; double f = Num(j, "dlss5CharacterIntensity", -1); same = f < 0; d5Face = same ? d5Detail : (float)f * 100; free(j); }
    nr = there(L"nvngx_dlssnr.dll"); j = LoadStatus(); if (j) { fpsReal = Num(j, "realFpsMilli", 0) / 1000; fpsShown = Num(j, "dlssFpsMilli", 0) / 1000; runN = (int)Num(j, "actualFramesPresented", 0); runs = Num(j, "appliedFrameGenerationOn", 0) != 0 && runN >= 2; bool mine = (DWORD)Num(j, "pid", 0) == GetCurrentProcessId(); if (runs && mine) ever = true; fgLive = mine && Num(j, "fgLifetimeExact", 0) != 0 ? (int)Num(j, "fgLifetimeLive", -1) : -1; liveModel = Num(j, "dlssgPresetLiveSwitch", 0) == 0 || !runs; d5State = (int)Num(j, "dlss5State", -1); d5Ms = Num(j, "dlss5GpuMs", -1); free(j); } else { fpsReal = fpsShown = 0; runs = false; d5State = fgLive = -1; }
}
static void Boot()
{
    wchar_t v[64]; IniGet(L"FrameGen", L"FGOutput", v, 64); fgOut = !wcscmp(v, L"dlssg") ? 2 : !wcscmp(v, L"xefg") ? 3 : !wcscmp(v, L"fsrfg") ? 1 : 0; IniGet(L"FrameGen", L"FGInput", v, 64); fgIn = !wcscmp(v, L"dlssg"); thru = !wcscmp(v, L"nvngxfg"); if (thru) { fgIn = 1; fgOut = 2; }
    // Bellekteki değer dosyadakiyle aynı değilse bulduğumuz yer yanlıştır: dokunulmaz, seçimler dosyaya yazılır.
    live = Cfg() && offLim > 0 && offFg > 0 && offNv > 0 && (!thru || offRatio > 0); if (live) { IniGet(L"Framerate", L"FramerateLimit", v, 64); float want = wcscmp(v, L"auto") ? (float)wcstod(v, 0) : 0, d = Chosen(offLim) - want; if (d > 0.6f || d < -0.6f) live = false; IniGet(L"DLSSG", L"InterpolationCount", v, 64); int n = wcscmp(v, L"auto") ? (int)wcstol(v, 0, 10) : 1; int now = GetI(offNv); if (now < 1 || now > 6 || (fgOut == 2 && now > n)) live = false; if (thru) { IniGet(L"DLSSG", L"OverrideInterpolationCount", v, 64); bool set = wcscmp(v, L"auto") != 0; auto q = Cfg() + offRatio; if (q[4] > 1 || (q[4] != 0) != set || (set && I32(q) != (int)wcstol(v, 0, 10))) live = false; } auto c = Cfg() + offFg; if (c[0] > 1 || c[1] > 1 || c[2] > 1) live = false; }
}
// aside: seçim oyunun üstündeki panelden geldi. O zaman başka bir iş parçacığındayız: OptiScaler'a kaydettirilmez, değerler dosyaya ayrıca yazılır (Write).
static bool aside;
static void Write();
static void Keep() { if (!live) later = 1; else if (shut) { if (!aside) Write(); } else if (!aside) api->SaveSettings(self); }

// ---------------------------------------------------------------- seçimler

static int Mode()      // 0 kapalı, -1 oyunun ayarı, 2..6
{
    if (thru) { int n; if (live) { if (!Has(offRatio, 4)) return -1; n = I32(Cfg() + offRatio); } else { wchar_t v[32]; IniGet(L"DLSSG", L"OverrideInterpolationCount", v, 32); if (!wcscmp(v, L"auto")) return -1; n = (int)wcstol(v, 0, 10); } return n < 1 ? 0 : n + 1; }
    int o = fgOut == 3 ? offXe : offNv; if (live) { if (fgIn && !Has(offFg, 1)) return -1; if (!GetB(offFg)) return 0; return fgOut == 1 ? 2 : o > 0 ? GetI(o) + 1 : 2; }
    wchar_t v[32]; IniGet(L"FrameGen", L"Enabled", v, 32); if (!wcscmp(v, L"auto") && fgIn) return -1; if (wcscmp(v, L"true")) return 0; IniGet(fgOut == 3 ? L"XeFG" : L"DLSSG", L"InterpolationCount", v, 32); int n = (int)wcstol(v, 0, 10); return n < 1 ? 2 : n + 1;
}
// Oyunun kendi kare üretiminde OptiScaler'ın sınırı ekrana çıkan kareyi sayar: ham kare sınırı çarpanla çarpılıp yazılır.
// Dosyada hep seçilen çarpana göre durur (oyunun ayarında 2x). Oyunun o an kaç kare gösterdiğine Follow bakar.
static int By() { if (!thru || raw) return 1; int m = Mode(); return m >= 2 ? m : m < 0 ? 2 : 1; }
static int Limit(); static void SetLimit(int);
static void SetMode(int m)
{
    if (thru)
    {
        int cap = Limit(), n = m < 2 ? 0 : m - 1; if (live) { if (m < 0) { auto c = Cfg() + offRatio; c[20] = 0; c[4] = 0; } else Set4(offRatio, &n); } else { wchar_t s[8]; swprintf(s, 8, L"%d", n); IniSet(L"DLSSG", L"OverrideInterpolationCount", m < 0 ? L"auto" : s); }
        if (cap > 0) SetLimit(cap); else Keep(); return;
    }
    int n = m - 1, o = fgOut == 3 ? offXe : offNv;
    if (live) { if (m < 0) Drop(offFg); else { if (m >= 2 && o > 0 && fgOut != 1) Set4(o, &n); SetB(offFg, m > 0); } if (fgOut == 3) later = 1; }
    else { wchar_t s[8]; swprintf(s, 8, L"%d", n); IniSet(L"FrameGen", L"Enabled", m < 0 ? L"auto" : m ? L"true" : L"false"); if (m >= 2 && fgOut != 1) IniSet(fgOut == 3 ? L"XeFG" : L"DLSSG", L"InterpolationCount", s); }
    Keep();
}
static int Limit() { int by = By(); if (live) return (int)(Chosen(offLim) / by + 0.5f); wchar_t v[32]; IniGet(L"Framerate", L"FramerateLimit", v, 32); return (int)(wcstod(v, 0) / by + 0.5); }
static void SetLimit(int n) { n *= By(); if (live) { float f = (float)n; Set4(offLim, &f); } else { wchar_t s[8]; swprintf(s, 8, L"%d", n); IniSet(L"Framerate", L"FramerateLimit", n ? s : L"auto"); } Keep(); }
// Oyun çarpanı kendisi değiştirirse ya da kare üretimini kapatırsa ham sınır yine tutsun: sınır o an gösterilen kareye göre yeniden hesaplanır. Yükseltmek hemen, düşürmek üç saniye sonra.
static void Follow()
{
    if (!thru || raw || !live) return; int want = Limit(); if (want < 1) return; int m = Mode(), n = m == 0 ? 1 : m >= 2 ? m : 2; if (m && ever) { int k = runs ? runN > 6 ? 6 : runN : 1; n = m >= 2 && k > m ? m : k; }
    static int low; float f = (float)(want * n), now = GetF(offLim); if (f > now + 0.5f) { low = 0; SetTemp(offLim, &f); } else if (f < now - 0.5f) { if (++low >= 5) { low = 0; SetTemp(offLim, &f); } } else low = 0;
}
static int Preset() { if (live && offPre > 0) return GetB(offOver) ? GetI(offPre) : 0; wchar_t v[32]; IniGet(L"DLSS", L"RenderPresetOverride", v, 32); if (wcscmp(v, L"true")) return 0; IniGet(L"DLSS", L"RenderPresetForAll", v, 32); return (int)wcstol(v, 0, 10); }
static void SetPreset(int n)
{
    if (live && offPre > 0) { Set4(offPre, &n); SetB(offOver, n != 0); Keep(); later = 1; return; }      // ReInitUpscalers çağrılmaz: OptiScaler DLSS'i yanlış giriş boyutuyla yeniden kuruyor, görüntü bozuluyordu (KCD2)
    wchar_t s[8]; swprintf(s, 8, L"%d", n); IniSet(L"DLSS", L"RenderPresetOverride", n ? L"true" : L"auto"); IniSet(L"DLSS", L"RenderPresetForAll", n ? s : L"auto"); later = 1;
}
static void Copy1(const wchar_t* from, const wchar_t* dir, const wchar_t* name) { wchar_t t[MAX_PATH * 4]; swprintf(t, MAX_PATH * 4, L"%ls\\%ls", dir, name); CopyFileW(from, t, FALSE); }
static void KeepLogs()
{
    wchar_t root[MAX_PATH], dir[MAX_PATH * 2], f[MAX_PATH * 4]; if (!GetEnvironmentVariableW(L"LOCALAPPDATA", root, MAX_PATH)) { Say("Kayıtlar saklanamadı."); return; }
    SYSTEMTIME t; GetLocalTime(&t); swprintf(dir, MAX_PATH * 2, L"%ls\\KareKat", root); CreateDirectoryW(dir, 0); wcscat(dir, L"\\kayitlar"); CreateDirectoryW(dir, 0);
    size_t n = wcslen(dir); swprintf(dir + n, MAX_PATH * 2 - n, L"\\%ls %04d%02d%02d_%02d%02d%02d oyundan", Exe, t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond); if (!CreateDirectoryW(dir, 0)) { Say("Kayıtlar saklanamadı."); return; }
    swprintf(f, MAX_PATH * 4, L"%ls\\OptiScaler.log", Game); Copy1(f, dir, L"OptiScaler.log"); swprintf(f, MAX_PATH * 4, L"%ls\\MFG-Unlocker\\RTXMFG-*", Game); WIN32_FIND_DATAW d; HANDLE h = FindFirstFileW(f, &d);
    if (h != INVALID_HANDLE_VALUE) { do { if (d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY || d.nFileSizeHigh || d.nFileSizeLow > 20u << 20) continue; swprintf(f, MAX_PATH * 4, L"%ls\\MFG-Unlocker\\%ls", Game, d.cFileName); Copy1(f, dir, d.cFileName); } while (FindNextFileW(h, &d)); FindClose(h); }
    Say("Kayıtlar KareKat'a kaydedildi.");
}

// ---------------------------------------------------------------- fps ölçümü (Panel.cs, class Board)
// OptiScaler iki süre tutar: oyunun kendi karesi ve ekrana çıkan kare (ms). İkisi art arda, aynı yerde yazılır; yeri oradan bulunur. Yalnızca okunur.
// Sonuç bellekte paylaşılır: göstergeyi KareKat çizer, "Sadece FPS / FPS ve diğerleri" seçimi iki yönlü geçer.
struct BoardMem { uint32_t magic, raw, shown, at, app, appAt, ask, fine, need;      // kareler binde bir; app ve ask: 0 yok, 1 kapalı, 2 sadece fps, 3 hepsi
    uint32_t hits, move, ver, calm, hold, held, spare; struct { uint32_t at, ms, usual; } hit[16]; };      // takılma kaydı: kaç takılma oldu, son ham karenin anı, sürüm, ham kare (gösterge kapalıyken de), son 16 takılma (süreler binde bir ms); hold, held: Keeper
static volatile BoardMem* board; static uint8_t** stPtr; static int offRaw = -1, offOut = -1, offCnt = -1, offAsk = -1, offMix = -1;
// offCnt: OptiScaler ekrana her kare çıkardığında bir artırdığı sayı. Süreyi yazdığı işlevde, süreden hemen sonra artar; aynı sayıyı başta günlüğüne de verir ("lea rax, [durum + yer]").
static void FindCount(size_t i)
{
    // Aynı yakınlıkta başka sayaçlar da artabilir (eski OptiScaler): günlüğe verilen tek sayı aranan sayıdır.
    auto b = img.text; int got = -1;
    for (size_t k = i; k < i + 0xA00 && k + 7 < img.size; k++)
    {
        if (b[k] != 0x48 || b[k + 1] != 0xFF || (b[k + 2] & 0xF8) != 0x80 || b[k + 2] == 0x84) continue; int d = I32(b + k + 3); if (d < 0x100 || d > 0x4000 || d & 7 || d == got) continue;
        bool told = false; for (size_t q = i > 0x200 ? i - 0x200 : 0; q < i && !told; q++) told = (b[q] & 0xFB) == 0x48 && b[q + 1] == 0x8D && (b[q + 2] & 0xC0) == 0x80 && I32(b + q + 3) == d;
        if (told) { if (got > 0) return; got = d; }
    }
    offCnt = got;
}
// offAsk: oyun DLSS Kare Üretimi'ni istiyor mu (1 bayt), ardından kaç kare istediği. Oyunun isteğini karşılayan işlev ikisini art arda karşılaştırır. Yalnızca OptiScaler'ın kendi yolunda (FGInput=dlssg) yazılır.
static void FindAsk()
{
    auto b = img.text; int got = -1; if (!b) return;
    for (size_t i = 0; i + 24 < img.size; i++) if (b[i] == 0x40 && b[i + 1] == 0x3A && (b[i + 2] & 0xC0) == 0x80 && b[i + 7] == 0x75 && b[i + 9] == 0x3B && (b[i + 10] & 0xC0) == 0x80 && b[i + 15] == 0x0F && b[i + 16] == 0x84) { int d = I32(b + i + 3); if (I32(b + i + 11) != d + 4 || d < 0x100 || d > 0x4000) continue; if (got > 0) return; got = d; }
    offAsk = got;
}
// offMix: oyun DirectX 11, kare üretimi OptiScaler'ın DirectX 12 ekranında mı (1). Kare sayısından 16 bayt önce durur; yeri, o alanlara yazılan değerlerden doğrulanır.
static void FindMix()
{
    auto b = img.text; offMix = -1; if (!b || offCnt < 0) return; int mix = 0, api = 0;
    for (size_t i = 0; i + 10 < img.size; i++) { if (b[i] != 0xC7 || (b[i + 1] & 0xF8) != 0x80 || b[i + 1] == 0x84) continue; int d = I32(b + i + 2), v = I32(b + i + 6); if (d == offCnt - 16) { mix += v == 1; } else if (d == offCnt - 24 && v >= 1 && v <= 3) api |= 1 << v; }
    if (mix >= 3 && api == 14) offMix = offCnt - 16;
}
static bool FindTimes()
{
    auto b = img.text; int n = 0; offCnt = offAsk = offMix = -1; if (!b) return false;
    for (size_t i = 0; i + 0xC0 < img.size; i++)
    {
        if (b[i] != 0xF2 || b[i + 1] != 0x0F || b[i + 2] != 0x11 || (b[i + 3] & 0xC0) != 0x80 || (b[i + 3] & 7) == 4) continue; int d = I32(b + i + 4); if (d < 0x100 || d > 0x4000 || d & 7) continue;
        uint8_t* p = 0; int same = 0; bool end = false;
        for (size_t k = i + 8; k < i + 0x70 && !end; k++)
        {
            if (b[k] == 0x48 && b[k + 1] == 0x8B && b[k + 2] == 0x05 && b[k + 7] == 0x48 && b[k + 8] == 0x85 && b[k + 9] == 0xC0) { auto q = b + k + 7 + I32(b + k + 3); if (!p) p = q; if (q != p) break; same++; k += 9; }
            else if (b[k] == 0xF2 && b[k + 1] == 0x0F && b[k + 2] == 0x11 && b[k + 3] == b[i + 3] && I32(b + k + 4) == d - 8) end = true;
        }
        if (end && same >= 2 && In(p, 8)) { if (++n > 1) { offCnt = -1; return false; } stPtr = (uint8_t**)p; offOut = d; offRaw = d - 8; FindCount(i); }
    }
    if (n != 1) { stPtr = 0; offRaw = offOut = offCnt = -1; } else { FindAsk(); FindMix(); } return n == 1;
}
static uint64_t Made() { if (offCnt < 0) return 0; auto s = *(uint8_t* volatile*)stPtr; uint64_t v = 0; if (s) memcpy(&v, s + offCnt, 8); return v; }
// Oyun kare üretimini istiyor mu: 1 evet, 0 hayır, -1 bilinmiyor
static int Asked() { if (offAsk < 0 || !stPtr || !fgIn || thru) return -1; auto s = *(uint8_t* volatile*)stPtr; return !s || s[offAsk] > 1 ? -1 : s[offAsk]; }
static bool Mixed() { if (offMix < 0 || !stPtr) return false; auto s = *(uint8_t* volatile*)stPtr; return s && I32(s + offMix) == 1; }
static double Ms(int o) { auto s = *(uint8_t* volatile*)stPtr; if (!s) return 0; double v; memcpy(&v, s + o, 8); return v > 0.2 && v < 2000 ? v : 0; }
// Her kare bu süreyi yeniden yazar: gösterge ya da panel açıkken milisaniyede bir bakılıp değişmeler sayılır.
// Gösterge kapalıyken dört milisaniyede bir yalnızca ham kareye bakılır (takılma kaydı). KareKat açık değilse hiç bakılmaz.
struct Count { double last; int n; void See(double v) { if (v != last) n++; last = v; } double Take(double sec) { double r = n / sec; n = 0; return r; } };
static Count ctRaw, ctOut;
static double Clock() { static LARGE_INTEGER f; if (!f.QuadPart) QueryPerformanceFrequency(&f); LARGE_INTEGER n; QueryPerformanceCounter(&n); return (double)n.QuadPart / f.QuadPart; }
static bool Near() { return board && board->appAt && GetTickCount() - board->appAt < 5000; }
static bool Wanted() { return Near() && (board->app >= 2 || board->need); }
// Takılma: bir ham kare, son 12 karenin en uzunundan belirgin uzun sürdü. Kareler kalıcı olarak yavaşladıysa (ağır sahne) üç kareden sonra yeni hal olağan sayılır.
// Oyunun kendi kare üretiminde kareler kümelenir (2, 2, 18 ms): en uzunuyla karşılaştırıldığı için bunlar takılma sayılmaz.
struct Hitch
{
    double last, past[12], from; int n, row;
    void Reset() { last = from = 0; n = row = 0; }
    void See(double v, double now)
    {
        if (v <= 0 || v == last) return; double gap = from ? (now - from) * 1000 : 0; last = v; from = now; if (gap > v * 4 && gap > 250) v = gap;      // sayaç uzun duruşu yazmadıysa duvar saati geçerli
        double top = 0; for (int i = 0; i < 12 && i < n; i++) if (past[i] > top) top = past[i];
        if (n >= 12 && v > top * 1.6 && v - top > 12 && ++row < 4) { auto b = board; if (b) { auto h = &b->hit[b->hits % 16]; h->at = GetTickCount(); h->ms = (uint32_t)(v * 1000); h->usual = (uint32_t)(top * 1000); MemoryBarrier(); b->hits = b->hits + 1; } return; }
        if (row >= 4) n = 0; row = 0; past[n % 12] = v; if (++n >= 1200) n = 12 + n % 12;
    }
};
static Hitch slow;
// bound: kare üretimi oyunun ekranına bağlandı mı, 1 evet, 0 hayır, -1 bilinmiyor. OptiScaler ham kareyi, oyun karelerini onun kare üreten ekranından gösterdiğinde yazar.
// O ekran açılmış ama oyun başka birinden gösteriyorsa hiç yazmaz: kare üretilmez, ham kare sınırı da tutmaz (Black Flag, 1 Ocak 2027). Oyun yeniden açılınca düzelir.
static volatile int bound = -1;
// Ekrandaki kare. Üretilen kareler arka arkaya, 1 ms'den kısa aralıkla çıkar; sürenin değişmesini saymak bir kısmını kaçırır (KCD2: 5x'te 160 yerine 110, 3x sanılıyordu).
// Bu yüzden OptiScaler'ın kendi kare sayısı (sure, saniyedeki artış) geçerlidir. O bulunamazsa: kare üretiliyorsa çarpan MFG-Unlocker'ın saydığı, o da yoksa seçilendir.
// Oyunun kendi kare üretiminde (thru) OptiScaler yalnızca ekrana çıkan kareyi görür: ham kare, çarpana bölünerek bulunur.
// DirectX 11 oyununda (Mixed) OptiScaler yalnızca oyunun karelerini sayar, üretilenleri görmez (Mafia, 1 Ocak 2027: 3x'te 120 yerine 40, "Kapalı"). Orada seçilen çarpan geçerlidir; kartta çalışan kare üretimi yoksa (fgLive 0) ya da oyun başka ekrandan gösteriyorsa (blind) değil.
static void Post(double sec, double sure = 0, bool blind = false)
{
    double r = ctRaw.Take(sec), o = ctOut.Take(sec); if (o < r) o = r; bool none = r <= 0; if (none) r = o;      // none: ham kare hiç yazılmadı, kare üretimi yok
    bool made = runs && runN > 1; int m = made ? runN > 6 ? 6 : runN : Mode(); if (!made && fgOut == 1 && m >= 2) m = 2; bool good = sure > 0 && sure > o * 0.95 - 2;
    if (thru) { if (good) o = sure; if (m >= 2 && (made || !control)) r = o / m; else r = o; }
    else
    {
        // DirectX 11 oyunlarında OptiScaler aynı kareyi iki kez sayabilir: üretim olduğuna dair başka iz yoksa fazlası yok sayılır.
        bool twice = good && !made && o < r * 1.2 && sure > r * 1.2 && (control || m == 0);
        bool unseen = Mixed() && !made && !none && !blind && m >= 2 && (fgOut != 2 || fgLive != 0) && (!good || twice || sure < r * 1.2);
        if (unseen) o = r * m; else if (good && !twice) o = sure; else if (!made && m >= 2 && o >= r * 1.25 && o < r * m) o = r * m;
        if (made && (!good || o < r * 1.2) && o < r * m) o = r * m; else if (none && !made) r = o;
    }
    if (board) { board->raw = (uint32_t)(r * 1000); board->shown = (uint32_t)(o * 1000); board->fine = stPtr != 0; board->at = GetTickCount(); }
}
static DWORD WINAPI Watch(void*)
{
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL); HANDLE t = CreateWaitableTimerExW(0, 0, 2, TIMER_ALL_ACCESS);      // 2: ince aralıklı saat (Windows 10 1803); yoksa Sleep
    // blind: ham kare hiç yazılmıyor (bound 0), yalnızca ekrandaki yazılıyor. Kare üretilmediği için ikisi aynıdır, takılma kaydı ekrandakine bakar.
    bool blind = false; Count back = {}; int lost = 0;
    for (;;)
    {
        if (!Near()) { slow.Reset(); while (!Near()) Sleep(250); board->move = GetTickCount(); } bool full = Wanted(); ctRaw.See(Ms(blind ? offOut : offRaw)); back.See(Ms(offRaw)); back.n = 0; double out0 = Ms(offOut); ctOut.See(Ms(offOut)); ctRaw.n = ctOut.n = 0; uint64_t had = Made(); double from = Clock(), now;
        do
        {
            LARGE_INTEGER d; d.QuadPart = full ? -10000 : -40000; if (!t || !SetWaitableTimer(t, &d, 0, 0, 0, FALSE) || WaitForSingleObject(t, 100) == WAIT_FAILED) Sleep(full ? 1 : 4);
            double v = Ms(blind ? offOut : offRaw); if (blind) back.See(Ms(offRaw)); int was = ctRaw.n; ctRaw.See(v); now = Clock(); if (ctRaw.n != was) board->move = GetTickCount(); slow.See(v, now); if (full) ctOut.See(Ms(offOut));
        } while (now - from < 1);
        uint64_t have = Made(); double sec = now - from, r = ctRaw.n / sec, sure = offCnt > 0 && have > had && have - had < 5000 ? (have - had) / sec : 0; if (thru && sure > r) r = sure; if (thru && runs && runN > 1) r /= runN; else if (thru && !control && Mode() >= 2) r /= Mode();      // SM86 sayı vermez, seçili çarpan geçerli
        if (blind && !thru && sure > r && sure < r * 1.3) { r = sure; ctRaw.n = (int)(sure * sec + 0.5); }      // eşit süren iki kare tek değişme görünür, kesin sayı varsa o geçerli
        bool dark = blind ? back.n < 3 : ctRaw.n == 0 && Ms(offOut) != out0; if (dark != blind) { blind = dark; slow.Reset(); }
        if (!fgOut || thru) bound = -1; else if (!blind && ctRaw.n > 2) { bound = 1; lost = 0; } else if (blind && ctRaw.n > 2 && ++lost >= 5) bound = 0;
        board->calm = (uint32_t)(r * 1000); if (full) Post(sec, sure, blind);
    }
}
// KareKat paneli açılınca bazı oyunlar (Mafia) tam ekranda sanıp kendini simge durumuna alır. Panel açıkken oyunun penceresinin küçültülmesi geri çevrilir.
// KareKat hold'u yazıp olayı verir; kanca kurulunca held aynı değer olur, panel ondan sonra açılır. Panel kapanınca (hold 0) ya da KareKat giderse kanca kalkar.
static bool Kept() { return board && board->hold && Near(); }
static LRESULT CALLBACK Stop(int code, WPARAM w, LPARAM l) { if (code == HCBT_MINMAX && Kept()) { int how = LOWORD(l); if (how == SW_SHOWMINIMIZED || how == SW_MINIMIZE || how == SW_SHOWMINNOACTIVE || how == SW_FORCEMINIMIZE) return 1; } return CallNextHookEx(0, code, w, l); }
struct Threads { DWORD id[16]; int n; };
static BOOL CALLBACK Gather(HWND h, LPARAM p) { auto t = (Threads*)p; DWORD pid = 0, id = GetWindowThreadProcessId(h, &pid); if (pid != GetCurrentProcessId() || !IsWindowVisible(h)) return TRUE; for (int i = 0; i < t->n; i++) if (t->id[i] == id) return TRUE; if (t->n < 16) t->id[t->n++] = id; return TRUE; }
static DWORD WINAPI Keeper(void* e)
{
    for (;;)
    {
        if (WaitForSingleObject((HANDLE)e, INFINITE) != WAIT_OBJECT_0) return 0; if (!Kept()) continue; Threads t = {}; EnumWindows(Gather, (LPARAM)&t); HHOOK k[16]; int n = 0;
        for (int i = 0; i < t.n; i++) { HHOOK x = SetWindowsHookExW(WH_CBT, Stop, 0, t.id[i]); if (x) k[n++] = x; }
        if (n) do { board->held = board->hold; Sleep(50); } while (Kept()); for (int i = 0; i < n; i++) UnhookWindowsHookEx(k[i]); board->held = 0;
    }
}
static void OpenBoard()
{
    wchar_t n[64]; swprintf(n, 64, L"Local\\KareKat-Fps-%lu", GetCurrentProcessId()); HANDLE m = CreateFileMappingW(INVALID_HANDLE_VALUE, 0, PAGE_READWRITE, 0, 4096, n); if (!m) return;
    auto v = (volatile BoardMem*)MapViewOfFile(m, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(BoardMem)); if (!v) { CloseHandle(m); return; } v->fine = stPtr != 0; v->ver = 2; v->magic = 0x314B4B46; board = v; if (stPtr) { HANDLE t = CreateThread(0, 0, Watch, 0, 0, 0); if (t) CloseHandle(t); }      // oyun kapanınca Windows siler
    swprintf(n, 64, L"Local\\KareKat-Tut-%lu", GetCurrentProcessId()); HANDLE e = CreateEventW(0, FALSE, FALSE, n); if (e) { HANDLE t = CreateThread(0, 0, Keeper, e, 0, 0); if (t) CloseHandle(t); }
}

// ---------------------------------------------------------------- menü

static void Draw(void*)
{
    Read(false); char s[200];
    api->Section("Kare üretimi");
    if (!fgOut) api->TextDisabled("Bu kurulumda kare üretimi yok. KareKat'ta oyunun sayfasından ekle.");
    else
    {
        const char* it[8]; int val[8], n = 0; it[n] = "Kapalı"; val[n++] = 0; if (fgIn) { it[n] = "Oyunun kendi ayarı"; val[n++] = -1; } it[n] = "2x"; val[n++] = 2; if (fgOut != 1) { static const char* x[] = { "3x", "4x", "5x", "6x" }; for (int i = 0; i < 4; i++) { it[n] = x[i]; val[n++] = i + 3; } }
        int now = Mode(), at = -1; for (int i = 0; i < n; i++) if (val[i] == now) at = i; if (api->Combo("Çarpan", &at, it, n, 0)) SetMode(val[at]); api->ItemTooltip(thru ? "Oyunun grafik ayarlarında DLSS Kare Üretimi açık olmalı." : "Oyun son seçtiğin çarpanla açılır.");
        if (thru && now != 0) { if (!control) api->TextDisabled("Oyunun grafik ayarlarında DLSS Kare Üretimi açık olmalı."); else if (runs) { snprintf(s, sizeof s, "Çalışıyor, %dx", runN > 6 ? 6 : runN); api->TextColored(0.42f, 0.8f, 0.37f, 1, s); } else api->TextColored(1, 0.78f, 0.25f, 1, "Oyunun grafik ayarlarından DLSS Kare Üretimi'ni aç. Açıksa oyunda birkaç saniye bekle."); }
        else if (now != 0 && bound == 0) api->TextColored(1, 0.78f, 0.25f, 1, "Kare üretimi bu açılışta oyuna bağlanamadı. Oyunu kapatıp yeniden aç.");
        else if (now != 0 && fgIn && !runs && Asked() == 0) api->TextColored(1, 0.78f, 0.25f, 1, "Kare üretilmiyor: oyunun kendi DLSS Kare Üretimi ayarı kapalı. Oyunun grafik ayarlarından aç.");
        if (fgOut == 2 && control) { static const char* m[] = { "A (kaliteli)", "B", "C (hızlı)", "NVIDIA App'teki" }; static const int v[] = { 1, 2, 3, 0 }; int k = -1; for (int i = 0; i < 4; i++) if (v[i] == fgModel) k = i; if (api->Combo("Kare üretimi modeli", &k, m, 4, 0)) { char q[8]; snprintf(q, 8, "%d", v[k]); Put("dlssgPreset", q); Read(true); if (!liveModel) later = 1; } api->ItemTooltip("A: daha temiz görüntü. B: yazı ve harita daha net. C: daha çok kare. Oyun açıkken değişir."); }
    }
    if (fgOut)
    {
        api->Section("Ham kare sınırı"); static const int v[] = { 0, 30, 35, 40, 45, 50, 55, 60 }; const char* it[9]; static char t[9][24]; int now = Limit(), at = -1, n = 8;
        for (int i = 0; i < 8; i++) { snprintf(t[i], 24, v[i] ? "%d kare" : "Sınır yok", v[i]); it[i] = t[i]; if (v[i] == now) at = i; } if (at < 0) { snprintf(t[8], 24, "%d kare", now); it[8] = t[8]; at = 8; n = 9; }
        bool can = raw != thru; api->Disabled(!can); if (api->Combo("Oyunun çizdiği kare", &at, it, n, 0) && at < 8) SetLimit(v[at]);
        // Listede olmayan sayı: sürgü bırakılınca geçer, Ctrl ile tıklayınca elle yazılır.
        static int32_t own = 0; static bool drag = false; static ULONGLONG drawn = 0; if (GetTickCount64() - drawn > 1000) drag = false; drawn = GetTickCount64(); if (!drag) own = now > 0 ? now : 60; if (api->SliderInt("Elle ayarla", &own, 20, 240, "%d kare")) drag = true; if (api->ItemDeactivatedAfterEdit()) { drag = false; if (own >= 20 && own <= 1000) SetLimit(own); } api->ItemTooltip("İstediğin sayıya kaydır. Ctrl ile tıklarsan sayıyı elle yazarsın."); api->Disabled(false); int m = Mode();
        if (!can) api->TextDisabled(thru ? "Sınır için oyunu kapat, KareKat'ı bir kez aç." : "Sınırı KareKat'tan bir kez seç, sonra buradan değiştirirsin."); else if (now > 0 && m >= 2) { snprintf(s, sizeof s, "%d ham kare, %dx ile ekranda %d.", now, m, now * m); api->TextDisabled(s); } else api->TextDisabled("Kare üretimi eklenmeden önceki kare. Kare üretimi kapalıyken de geçerli.");
    }
    if (board && stPtr)
    {
        api->Section("Fps göstergesi"); static const char* m[] = { "Kapalı", "Sadece FPS", "FPS ve diğerleri" }; bool on = board->app && GetTickCount() - board->appAt < 5000; int k = (int)(board->ask ? board->ask : board->app) - 1; if (k < 0 || k > 2) k = 0;
        api->Disabled(!on); if (api->Combo("Gösterge", &k, m, 3, 0)) board->ask = k + 1; api->Disabled(false); api->ItemTooltip("Diğerleri: ham kare, çarpan, ekran kartının sıcaklığı ve yükü, bellek, işlemci yükü ve ölçülebiliyorsa gecikme.");
        if (!on) api->TextDisabled("Göstergeyi KareKat çizer: KareKat açık olmalı, bu oyunda paneli kapatılmamış olmalı.");
    }
    api->Section("DLSS"); { static const char* m[] = { "Oyun seçsin", "J", "K", "L", "M" }; static const int v[] = { 0, 10, 11, 12, 13 }; int now = Preset(), k = -1; for (int i = 0; i < 5; i++) if (v[i] == now) k = i; if (api->Combo("DLSS modeli", &k, m, 5, 0)) SetPreset(v[k]); api->ItemTooltip("Kalite ve Dengeli'de K, Performans'ta M, Ultra Performans'ta L önerilir."); }
    api->Section("DLSS 5");
    if (!nr) api->TextDisabled("Bu oyunda DLSS 5 kurulu değil. KareKat'ta DLSS 5 sekmesinden kur.");
    else if (!control) api->TextDisabled("DLSS 5 ayar dosyası bulunamadı. KareKat'ta Onar'a bas.");
    else
    {
        if (api->Checkbox("Açık", &d5)) { Put("dlss5", d5 ? "true" : "false"); Read(true); } api->SameLine(); if (api->Checkbox("Yarım hız", &half)) { Put("dlss5Boost", half ? "true" : "false"); Read(true); } api->ItemTooltip("Her iki karede bir çalışır, yük yaklaşık yarıya iner. Titreme yapabilir.");
        // Titremeye yol açabilecek iki şey: iki karede bir çalışması ve çözünürlüğünün oyun sırasında kendiliğinden inip çıkması.
        api->SameLine(); if (api->Checkbox("Titremeyi azalt", &calm)) { if (calm) Put("dlss5Boost", "false"); Put("dlss5ResolutionScaleAuto", calm ? "false" : "true"); Read(true); } api->ItemTooltip("DLSS 5 her karede ve sabit çözünürlükte çalışır. Biraz fps götürür.");
        // Açık olması yetmez: gerçekten işliyor mu, MFG-Unlocker'ın durum dosyası söyler.
        if (d5) { const char* w = 0; if (d5State == 2) { if (d5Ms > 0) snprintf(s, sizeof s, "Çalışıyor, kare başına %.1f ms", d5Ms); else snprintf(s, sizeof s, "Çalışıyor"); api->TextColored(0.42f, 0.8f, 0.37f, 1, s); }
            else if (d5State == 1) w = "Oyunun 3B görüntüsü bekleniyor. Kayda gir, birkaç saniye dolaş."; else if (d5State == 3) w = "Çalışmıyor: DLSS 5 dosyası yüklenmedi."; else if (d5State == 4) w = "Çalışmıyor: ekran kartı ya da sürücü kabul etmedi."; else if (d5State == 5) w = "Çalışmıyor: daha yeni bir sürücü istiyor."; else if (d5State == 6 || d5State == 7) w = "Çalışmıyor: başlatılamadı. Kayıtları sakla ve KareKat'tan bildir."; else if (d5State == 8) w = "Çalışmıyor: başka bir mod DLSS 5'i kullanıyor."; else if (d5State >= 9) w = "Çalışmıyor: oyun gereken görüntü bilgisini vermiyor.";
            if (w) api->TextColored(1, 0.78f, 0.25f, 1, w); }
        api->Disabled(!d5);
        static const float L[3][4] = { { 50, 0, 100, 100 }, { 100, 0, 100, 100 }, { 100, 1, 150, 150 } }; int k = 3; for (int i = 0; i < 3; i++) if (same && d5Model == (int)L[i][1] && (int)(d5All + .5f) == (int)L[i][0] && (int)(d5Detail + .5f) == (int)L[i][2] && (int)(d5Tone + .5f) == (int)L[i][3]) k = i;
        static const char* g[] = { "Hafif", "Dengeli (önerilen)", "Güçlü", "Özel" }; if (api->Combo("Görünüm", &k, g, k == 3 ? 4 : 3, 0) && k < 3) { char q[8]; snprintf(q, 8, "%d", (int)L[k][1]); PutF("dlss5OverallIntensity", L[k][0] / 100); Put("dlss5Model", q); PutF("dlss5StructureIntensity", L[k][2] / 100); PutF("dlss5ToneIntensity", L[k][3] / 100); Put("dlss5CharacterIntensity", "-1"); Read(true); }
        // Sabit çözünürlük titretmez. Kare hızına göre kendisi değiştiriyorsa (Titremeyi azalt kapalı) bu, çıkabileceği en yüksek değerdir.
        { static const int v[] = { 100, 85, 75, 50 }; static const char* q[] = { "Tam", "%85", "%75 (8 GB kartta önerilen)", "%50 (en hızlı)", "Özel" }; int c = 4; for (int i = 0; i < 4; i++) if (v[i] == d5Scale) c = i; if (api->Combo("Çözünürlük", &c, q, c == 4 ? 5 : 4, 0) && c < 4) { char t[8]; snprintf(t, 8, "%d", v[c]); Put("dlss5ResolutionScale", t); Read(true); } api->ItemTooltip("Düşürünce DLSS 5 daha az kare ve bellek yer, ayrıntı biraz azalır. Değişirken görüntü yarım saniye durabilir."); }
        static const char* m[] = { "A: Nötr", "B: Zengin", "C: Yumuşak" }; if (api->Combo("Model", &d5Model, m, 3, 0)) { char q[8]; snprintf(q, 8, "%d", d5Model); Put("dlss5Model", q); Read(true); }
        // Kaydırırken dosyadan gelen değer sürgüyü geri çekmesin: bırakılınca yazılır.
        struct { const char* n; float* v; const char* key; float max; } sl[] = { { "Yoğunluk", &d5All, "dlss5OverallIntensity", 100 }, { "Ayrıntı", &d5Detail, "dlss5StructureIntensity", 200 }, { "Işık ve ton", &d5Tone, "dlss5ToneIntensity", 200 }, { "Yüz ve ten", &d5Face, "dlss5CharacterIntensity", 200 } };
        for (int i = 0; i < 4; i++) { if (i == 3) { bool b = same; if (api->Checkbox("Yüz ve ten ayrıntı ile aynı", &b)) { if (b) Put("dlss5CharacterIntensity", "-1"); else PutF("dlss5CharacterIntensity", d5Detail / 100); Read(true); } if (same) break; } if (api->SliderFloat(sl[i].n, sl[i].v, 0, sl[i].max, "%%%.0f")) readAt = GetTickCount(); if (api->ItemDeactivatedAfterEdit()) { PutF(sl[i].key, *sl[i].v / 100); Read(true); } }
        api->Disabled(false);
    }
    api->Section("KareKat"); if (api->Button("Kayıtları sakla")) KeepLogs(); api->ItemTooltip("Bu oyunun günlüklerini KareKat'ın kayıt klasörüne kopyalar.");
    if (saidAt && GetTickCount() - saidAt < 6000) { api->SameLine(); api->Text(said); }
    if (later) api->TextColored(1, 0.78f, 0.25f, 1, "Son seçimin bir kısmı oyunu yeniden açınca geçerli olur.");
    api->TextDisabled("Seçimler kendiliğinden kaydedilir. Menüyü açtığın tuşla kapanır.");
}

// ---------------------------------------------------------------- KareKat'ın paneli (Panel.cs)
// Panel ayrı bir pencere: seçimi karekat-komut.txt dosyasına yazar, burada okunup hemen uygulanır. Şu anki değerler karekat-durum.txt ile geri söylenir.

// Göstergenin yeri ve biçimi "ShowFps" alanının hemen ardındadır: bool 6 bayt, sonra 4'e hizalı iki sayı. Varsayılanları (0 ve 5) tutmuyorsa dokunulmaz.
static int Corner() { return offShow > 0 ? (offShow + 6 + 3) & ~3 : -1; }
static bool CanShow() { if (!Cfg() || offShow <= 0) return false; auto c = Cfg(); int p = Corner(); return c[offShow] <= 1 && c[offShow + 1] <= 1 && c[offShow + 2] <= 1 && I32(c + p + 8) == 0 && I32(c + p + 24 + 8) == 5; }
static int Shown() { if (!CanShow()) return -1; if (!GetB(offShow)) return 0; int p = GetI(Corner()); return p >= 0 && p <= 3 ? p + 1 : 1; }
// Göstergenin yazı boyu: "FpsScale" okunduktan sonra yazıldığı alan ("mov byte [ayar + yer + 20], 0" ve "mov [ayar + yer], rax"). Tek yerde bulunmazsa boyuta dokunulmaz.
static int offScale = -1;
static void FindScale()
{
    auto b = img.text; int got = -1; if (!b || offShow <= 0) return;
    for (size_t i = 0; i + 0x140 < img.size; i++)
    {
        if (b[i] != 0x48 || b[i + 1] != 0x8D || b[i + 2] != 0x15 || !Text(b + i + 7 + I32(b + i + 3), "FpsScale")) continue;
        for (size_t k = i + 7; k < i + 0x120; k++) { if (b[k] != 0xC6 || (b[k + 1] & 0xF8) != 0x80 || b[k + 6] != 0) continue; int d = I32(b + k + 2) - 20; bool put = false; for (size_t q = k; q < k + 0x40; q++) if (b[q] == 0x48 && b[q + 1] == 0x89 && (b[q + 2] & 0xF8) == 0x80 && I32(b + q + 3) == d) put = true; if (!put) break; if (got > 0 && got != d) return; got = d; break; }
    }
    if (got > Corner() + 24 && got < Corner() + 0x400 && !(got & 3)) offScale = got;
}
static void SetScale(int n)      // yüzde; 100: OptiScaler'ın kendi boyu
{
    if (!CanShow() || offScale < 0) return; auto c = Cfg() + offScale; if (c[4] > 1 || (c[4] && !(GetF(offScale) >= 0.4f && GetF(offScale) <= 3.1f))) return;
    if (n == 100) { c[20] = 0; c[4] = 0; IniSet(L"Menu", L"FpsScale", L"auto"); return; } float f = n / 100.0f; Set4(offScale, &f); wchar_t s[8]; swprintf(s, 8, L"%d.%02d", n / 100, n % 100); IniSet(L"Menu", L"FpsScale", s);
}
static void SetShown(int n)      // 0 kapalı, 1..4 köşe ve ayrıntılar, 11..14 köşe ve yalnızca fps sayısı
{
    if (!CanShow()) return; if (n > 0) { int only = n > 10, p = (n -= only * 10) - 1, type = only ? 0 : 2; if (only || !Has(Corner() + 24, 4) || GetI(Corner() + 24) == 0) Set4(Corner() + 24, &type); Set4(Corner(), &p); wchar_t s[8]; swprintf(s, 8, L"%d", p); IniSet(L"Menu", L"FpsOverlayPos", s); swprintf(s, 8, L"%d", GetI(Corner() + 24)); IniSet(L"Menu", L"FpsOverlayType", s); }
    SetB(offShow, n > 0); IniSet(L"Menu", L"ShowFps", n > 0 ? L"true" : L"false");
}
static void Write()      // bellektekiler dosyaya: oyun bir dahaki sefere de böyle açılsın
{
    if (!live) return; wchar_t s[16]; int m = Mode();
    if (thru) { swprintf(s, 16, L"%d", m < 2 ? 0 : m - 1); IniSet(L"DLSSG", L"OverrideInterpolationCount", m < 0 ? L"auto" : s); }
    else { IniSet(L"FrameGen", L"Enabled", m < 0 ? L"auto" : m ? L"true" : L"false"); if (m >= 2 && fgOut != 1) { swprintf(s, 16, L"%d", m - 1); IniSet(fgOut == 3 ? L"XeFG" : L"DLSSG", L"InterpolationCount", s); } }
    int l = (int)(Chosen(offLim) + 0.5f); swprintf(s, 16, L"%d", l); IniSet(L"Framerate", L"FramerateLimit", l ? s : L"auto");
    if (offPre > 0) { int p = Preset(); swprintf(s, 16, L"%d", p); IniSet(L"DLSS", L"RenderPresetOverride", p ? L"true" : L"auto"); IniSet(L"DLSS", L"RenderPresetForAll", p ? s : L"auto"); }
}
// Menünün açma tuşu OptiScaler'ın kendi sayfasından değiştirildiyse: Rockstar'ın kilitlediği klasörde OptiScaler bunu kaydedemiyor, oyun yeniden açılınca Backspace'e dönüyordu.
static void KeepKey()
{
    static int was = 0; if (offKey <= 0 || !Cfg()) return; int k = GetI(offKey); if (k <= 0 || k > 0xFE) return;
    if (!was) { wchar_t v[32]; IniGet(L"Menu", L"ShortcutKey", v, 32); int f = wcscmp(v, L"auto") ? (int)wcstol(v, 0, 0) : k; if (f != k) { offKey = -1; return; } was = k; return; }      // bellekteki dosyadakiyle aynı değilse yer yanlıştır
    if (k == was) return; was = k; wchar_t s[8]; swprintf(s, 8, L"0x%02x", k); IniSet(L"Menu", L"ShortcutKey", s);
}
static void Listen()
{
    // 0 her zamanki ad, 1 süreç numaralı ad: ilki kilitlenirse ikincisi kullanılır.
    static wchar_t cmds[2][MAX_PATH * 2 + 40], anss[2][MAX_PATH * 2 + 40]; for (int i = 0; i < 2; i++) { wchar_t no[24] = L""; if (i) swprintf(no, 24, L"-%lu", GetCurrentProcessId()); swprintf(cmds[i], MAX_PATH * 2 + 40, L"%ls\\OptiScaler\\plugins\\karekat-komut%ls.txt", Game, no); swprintf(anss[i], MAX_PATH * 2 + 40, L"%ls\\OptiScaler\\plugins\\karekat-durum%ls.txt", Game, no); } static char was[400]; bool own = false; int seen = 0;
    DeleteFileW(cmds[0]);      // oyun kapalıyken kalmış eski komut
    for (int turn = 0;; turn++)
    {
        Sleep(200); bool got = false; if (turn % 5 == 1) KeepKey();
        // Kilit oyun açıldıktan sonra gelir. Bir dakikada gelmediyse bu oyunda kilitleyen yoktur, ayar dosyası bırakılır.
        if (!shut && turn % 5 == 0) { seen = Locked(Ini) ? seen + 1 : 0; if (seen > 1) { shut = true; api->Log(self, OptiLog_Info, "KareKat: dosyalar kilitlendi, seçimler ayrı dosyada"); } }
        if (!shut && !moved && turn == 300 && grip != INVALID_HANDLE_VALUE) { HANDLE h = grip; grip = INVALID_HANDLE_VALUE; CloseHandle(h); }
        for (int k = 0; k < 2; k++) if (GetFileAttributesW(cmds[k]) != INVALID_FILE_ATTRIBUTES)
        {
            char* c = Load(cmds[k], 4000); size_t cn = c ? strlen(c) : 0; if (cn && c[cn - 1] == '\n' && DeleteFileW(cmds[k]))      // yarım yazılmış komut silinmez, tamamı gelince okunur
           
            {
                got = true; aside = true; for (char* p = strtok(c, "\r\n"); p; p = strtok(0, "\r\n")) { char* e = strchr(p, '='); if (!e) continue; *e = 0; int v = atoi(e + 1); if (!strcmp(p, "mode") && v >= -1 && v <= 6 && v != 1) SetMode(v); else if (!strcmp(p, "limit") && v >= 0 && v <= 1000) SetLimit(v); else if (!strcmp(p, "preset") && v >= 0 && v <= 26) SetPreset(v); else if (!strcmp(p, "fps") && (v >= 0 && v <= 4 || v >= 11 && v <= 14)) SetShown(v); else if (!strcmp(p, "fpsboy") && v >= 50 && v <= 300) SetScale(v); } Write(); aside = false;
            }
            free(c);
        }
        if (!got && turn % 3) continue; Read(false); if (!got) Follow(); char s[400]; snprintf(s, sizeof s, "pid=%lu\nmode=%d\nlimit=%d\npreset=%d\nlive=%d\ncan=%d\nlater=%d\nfps=%d\nruns=%d\ntimes=%d\nasks=%d\nbound=%d\nmix=%d\nborn=%d\n", GetCurrentProcessId(), Mode(), Limit(), Preset(), live, raw != thru, later, Shown(), runs, runN, Asked(), bound, Mixed(), fgLive);
        if (shut && !own) { own = true; *was = 0; }
        if (got || strcmp(s, was)) { strcpy(was, s); if (!Save(anss[own], s) && !own) { own = true; Save(anss[1], s); } }
    }
}

static int doors; static volatile LONG grown;      // Widen: kaç yerden bağlandı, kaç yığın büyütüldü
static DWORD WINAPI Start(void*)
{
    // OptiScaler yüklenirken menüye dokunulmaz. Sona kaydolan sayfa en alttadır, menü onunla açılır.
    Sleep(1500); Locate(); FindTimes(); FindScale(); OpenBoard(); Boot(); bool ok = api->RegisterTab(self, "KareKat", "Çarpan, ham kare, model ve DLSS 5", &Draw, 0); if (ok && firstTab && *firstTab == 0) *firstTab = 0x7FFFFFFF;
    char s[300]; snprintf(s, sizeof s, "KareKat menusu: kayit=%d, ayarlar=%d/%d/%d/%d/%d/%d, ham=%d, dogrudan=%d, gosterge=%d, ilk sayfa=%d, canli=%d, yigin=%d/%ld, kilitli=%d/%d, tus=%d, fps=%d/%d/%d, istek=%d, boy=%d", ok, offFg, offNv, offXe, offLim, offOver, offRatio, raw, thru, offShow, firstTab != 0, live, doors, grown, shut, moved, offKey, offRaw, offOut, offCnt, offAsk, offScale); api->Log(self, OptiLog_Info, s); Listen(); return 0;
}
extern "C" __declspec(dllexport) bool OptiPluginInit(const OptiPluginApi* a, OptiPlugin* p)
{
    if (!a || !p || a->version < 3 || a->size < offsetof(OptiPluginApi, Log) + sizeof(a->Log)) return false; api = a; self = p;
    GetModuleFileNameW(me, Game, MAX_PATH); for (int i = 0; i < 3; i++) { auto q = wcsrchr(Game, L'\\'); if (!q) return false; *q = 0; }      // oyun\OptiScaler\plugins\KareKat.asi
    swprintf(Ini, MAX_PATH * 2, L"%ls\\OptiScaler.ini", Game); swprintf(Control, MAX_PATH * 2, L"%ls\\MFG-Unlocker\\RTXMFG-Universal.json", Game); swprintf(Status, MAX_PATH * 2, L"%ls\\MFG-Unlocker\\RTXMFG-Universal.status.json", Game);
    wchar_t e[MAX_PATH]; GetModuleFileNameW(0, e, MAX_PATH); auto n = wcsrchr(e, L'\\'); wcscpy(Exe, n ? n + 1 : L"oyun"); auto d = wcsrchr(Exe, L'.'); if (d) *d = 0;
    // MFG-Unlocker bizden sonra yüklenir: ayar dosyası şimdiden kilitliyse ona aynı içerikte, serbest bir dosya gösterilir. Kilit çoğunlukla birkaç saniye sonra gelir;
    // dosyayı yazmak için açık tutarsak kilitleyen onu kapamaz, biz yine okuyup yazdırırız (herkese açık paylaşım).
    if (Locked(Control)) { wchar_t f[MAX_PATH * 2]; swprintf(f, MAX_PATH * 2, L"%ls\\MFG-Unlocker\\RTXMFG-Universal.canli-%lu.json", Game, GetCurrentProcessId()); if (CopyFileW(Control, f, FALSE) && SetEnvironmentVariableW(L"RTX_MFG_CONFIG_PATH", f)) { SetFileAttributesW(f, FILE_ATTRIBUTE_NORMAL); wcscpy(Control, f); moved = true; } }
    grip = CreateFileW(Control, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, 0, OPEN_EXISTING, 0, 0);
    shut = Locked(Ini); swprintf(Rest, MAX_PATH * 2 + 48, L"%ls\\OptiScaler\\plugins\\karekat-kalan-%lu.txt", Game, GetCurrentProcessId());
    HANDLE t = CreateThread(0, 0, Start, 0, 0, 0); if (t) CloseHandle(t); return t != 0;
}
// RTX 20 ve 30 (KareKat yanımıza karekat-yigin.txt koyduysa): Unreal'ın görüntü iş parçacığının yığını 512 KB. NVIDIA'nın kare üretimi oraya sığmıyor;
// OptiScaler daha büyük bir yığına atlayınca da MFG-Unlocker isteği Streamline'dan geliyor saymayıp geri çeviriyor (RoboCop, RTX 3070, 27 Aralık 2026).
// Oyunun açtığı küçük yığınlar baştan 2 MB ayrılır: yalnızca adres yeridir, bellek kullanıldıkça harcanır. Oyunun dosyasına dokunulmaz.
typedef HANDLE(WINAPI* MakeThread)(LPSECURITY_ATTRIBUTES, SIZE_T, LPTHREAD_START_ROUTINE, LPVOID, DWORD, LPDWORD);
static MakeThread make; static const SIZE_T Room = 2 << 20;
static HANDLE WINAPI Roomy(LPSECURITY_ATTRIBUTES a, SIZE_T n, LPTHREAD_START_ROUTINE f, LPVOID p, DWORD flags, LPDWORD id)
{
    if (n && n < Room && (flags & STACK_SIZE_PARAM_IS_A_RESERVATION)) { n = Room; InterlockedIncrement(&grown); } return make(a, n, f, p, flags, id);
}
static void Widen()
{
    wchar_t f[MAX_PATH * 2]; DWORD k = GetModuleFileNameW(me, f, MAX_PATH); auto q = k ? wcsrchr(f, L'\\') : 0; if (!q) return; wcscpy(q + 1, L"karekat-yigin.txt"); if (GetFileAttributesW(f) == INVALID_FILE_ATTRIBUTES) return;
    make = (MakeThread)GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "CreateThread"); auto b = (uint8_t*)GetModuleHandleW(0); if (!make || !b) return;
    auto nt = (IMAGE_NT_HEADERS*)(b + ((IMAGE_DOS_HEADER*)b)->e_lfanew); auto d = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT]; if (!d.VirtualAddress) return; DWORD all = nt->OptionalHeader.SizeOfImage;
    for (auto i = (IMAGE_IMPORT_DESCRIPTOR*)(b + d.VirtualAddress); i->Name && i->FirstThunk && i->Name < all && i->FirstThunk < all; i++)
        for (auto t = (void**)(b + i->FirstThunk); *t; t++)
            if (*t == (void*)make) { DWORD old; if (VirtualProtect(t, 8, PAGE_READWRITE, &old)) { *t = (void*)&Roomy; VirtualProtect(t, 8, old, &old); doors++; } }
}
BOOL WINAPI DllMain(HINSTANCE h, DWORD why, LPVOID) { if (why == DLL_PROCESS_ATTACH) { me = h; DisableThreadLibraryCalls(h); Widen(); } return TRUE; }
