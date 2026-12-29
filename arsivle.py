#!/usr/bin/env python3
"""Yapımcıların her sürümünü bu depoya kopyalar ve KareKat'ın okuduğu listeleri yazar.

İki mod izlenir: SM86 (surumler.json) ve MFG-Unlocker (mfgu.json).

- Yeni sürüm: yapımcının ZIP'i olduğu gibi saklanır. SM86'da ayrıca yalnızca kare üretimi dosyalarını içeren küçük bir ZIP yapılır.
- Yapımcı bir sürümü ya da sayfasını silerse buradaki kopyaya dokunulmaz.
- Yapımcı aynı sürüm adıyla farklı dosya yüklerse eskisi silinmez, yenisi "+tarih" ekiyle ayrıca saklanır.
- Yapımcı deposunun adını değiştirirse depo numarasıyla takip edilir.
- Açık lisanslı DLSS 5 projeleri de (ACIK listesi) yapımcısının adı, lisansı ve kaynak koduyla birlikte saklanır.
  NVIDIA'ya ait dosyalar (nvngx_*.dll, sl.*.dll) saklanmaz: dağıtma izni yok.
İndirilen dosyalar çalıştırılmaz.
"""
import base64, datetime, hashlib, io, json, os, re, shutil, subprocess, sys, tempfile, urllib.error, urllib.request, zipfile

API = os.environ.get("GITHUB_API_URL", "https://api.github.com")
YUKLE = os.environ.get("KAREKAT_UPLOAD_URL", "https://uploads.github.com")
BURASI = os.environ["GITHUB_REPOSITORY"]
TOKEN = os.environ.get("GITHUB_TOKEN", "")
KAYNAKLAR = [
    {"ad": "SM86", "depo": "sdli1995/dlssg_for_sm86", "liste": "surumler.json", "durum": None, "on_ek": "", "en_az": (0, 4, 0)},
    # Etiketler "mfgu-1.8.1" biçiminde: iki modun sürüm adları bu depoda karışmasın.
    {"ad": "MFG-Unlocker", "depo": "dashdogy/MFG-Unlocker", "liste": "mfgu.json", "durum": "mfgu", "on_ek": "mfgu-", "en_az": (1, 8, 0)},
]
# Yalnızca lisansı kopyalamaya izin veren projeler. "metin" lisans dosyasında aranır; bir gün değişirse yeni sürümler saklanmaz.
ACIK = [
    {"ad": "OptiScaler", "depo": "optiscaler/OptiScaler", "lisans": "GPL-3.0", "metin": "GNU GENERAL PUBLIC LICENSE", "sec": r"\.(7z|zip)$"},
    {"ad": "DLSS5-Feeder", "depo": "jlrouzies-fr/DLSS5-Feeder", "lisans": "MIT", "metin": "Permission is hereby granted, free of charge", "sec": r"^DLSS5-Feeder.*\.zip$"},
    {"ad": "Reflex2Warp", "depo": "JeanueOW/reflex2warp", "lisans": "MIT", "metin": "Permission is hereby granted, free of charge", "sec": r"^reflex2warp-.*\.zip$"},
    {"ad": "FrameWarp", "depo": "chasmlol/reflex2-framewarp-reshade", "lisans": "MIT", "metin": "Permission is hereby granted, free of charge", "sec": r"\.addon64$"},
    # RenoDX her gün yeni derleme yayımlıyor: yalnızca DLSS parçaları, en çok ayda bir saklanır.
    {"ad": "RenoDX", "depo": "clshortfuse/renodx", "lisans": "MIT", "metin": "Permission is hereby granted, free of charge", "sec": r"^renodx-dlss[\w\-+.]*\.addon(64|32)$", "gunluk": True},
]
# KareKat'ın kurduğu belirli sürümler: yapımcı silse bile kalsın. Dosya, KareKat'ın beklediği özetle birebir aynıysa saklanır.
SABIT = [
    {"ad": "OptiScaler", "etiket": "karekat-optiscaler-10.0-20261219", "depo": "optiscaler/OptiScaler", "lisans": "GPL-3.0", "metin": "GNU GENERAL PUBLIC LICENSE",
     "adres": "https://github.com/optiscaler/OptiScaler-nightly/releases/download/nightly-20261219/OptiScaler_v10.0.0-pre1_20261219_b5b4ec1c.7z",
     "sha256": "5de9662ed36ba40817214f67ac1383e1ed10b7b977516d24d2235786922b5718", "kaynak": "b5b4ec1c"},
    {"ad": "OptiScaler (MFG-Unlocker derlemesi)", "etiket": "karekat-optiscaler-mfgunlocker-v1.8.1", "depo": "dashdogy/OptiScaler", "lisans": "GPL-3.0", "metin": "GNU GENERAL PUBLIC LICENSE",
     "adres": "https://github.com/dashdogy/OptiScaler/releases/download/mfgunlocker-v1.8.1/OptiScaler.dll",
     "sha256": "4851a6933f039a6048ff4adc04fc360782848dc2b15f94636aa23f09ffa13484", "kaynak": "mfgunlocker-v1.8.1"},
    {"ad": "Reflex2Warp", "etiket": "karekat-reflex2warp-v0.8.0", "depo": "JeanueOW/reflex2warp", "lisans": "MIT", "metin": "Permission is hereby granted, free of charge",
     "adres": "https://github.com/JeanueOW/reflex2warp/releases/download/v0.8.0/reflex2warp-v0.8.0.zip",
     "sha256": "9a13f39ab853c10295ab1b0cb80f0c247f18b4928bb38664843ed6a73089642f", "kaynak": "v0.8.0"},
    {"ad": "FrameWarp (Cyberpunk 2077)", "etiket": "karekat-framewarp-v0.6.0", "depo": "chasmlol/reflex2-framewarp-reshade", "lisans": "MIT", "metin": "Permission is hereby granted, free of charge",
     "adres": "https://github.com/chasmlol/reflex2-framewarp-reshade/releases/download/v0.6.0/FrameWarp.addon64",
     "sha256": "b01a21ef6b5b3c5bb42eff6f1fc20a3a997dc2310ebe7a95d07f652a23d85c3c", "kaynak": "v0.6.0"},
]
# KareKat'taki OptiScaler sürümleri: MFG-Unlocker yapımcısının derlemesi + onun derlendiği gecelik paket. Liste mfgu.json'da "optiscaler" altında durur.
CIFT = {"derleme": "dashdogy/OptiScaler", "gecelik": "optiscaler/OptiScaler-nightly", "kod": "optiscaler/OptiScaler", "metin": "GNU GENERAL PUBLIC LICENSE", "en_az": (1, 8, 2)}
YASAK = re.compile(r"^(nvngx_[\w.\-]+\.(dll|bin)|sl\.[\w.\-]+\.dll)$", re.I)
GEREKLI = ["version.dll", "dlssg_sm86.ini", "dlssg_sm86/backend/", "dlssg_sm86/kernels/", "dlssg_sm86/runtime/"]
ISTENEN = re.compile(r"^(version\.dll|dlssg_sm86\.ini|LICENSE\.md|THIRD_PARTY_NOTICES\.txt|alternatives/[\w\-]+\.dll|dlssg_sm86/(?!sr/|rr/|logs/|jit/)[\w\-]+/[\w\-.]+)$", re.I)


def istek(url, veri=None, tur="application/json", yontem=None, kimlik=True):
    r = urllib.request.Request(url, data=veri, method=yontem)
    r.add_header("User-Agent", "karekat-arsiv")
    r.add_header("Accept", "application/vnd.github+json")
    # Jeton yalnızca GitHub'ın kendi API adreslerine gider, indirme adreslerine gitmez.
    if kimlik and TOKEN and (url.startswith(API) or url.startswith(YUKLE)):
        r.add_header("Authorization", "Bearer " + TOKEN)
    if veri is not None:
        r.add_header("Content-Type", tur)
    return urllib.request.urlopen(r, timeout=300)


def api(yol, veri=None, yontem=None):
    with istek(yol if yol.startswith("http") else API + yol, None if veri is None else json.dumps(veri).encode(), yontem=yontem) as c:
        m = c.read()
        return json.loads(m) if m else None


def oku(ad, yoksa):
    try:
        with open(ad, encoding="utf-8") as f:
            return json.load(f)
    except (OSError, ValueError):
        return yoksa


def yaz(ad, veri):
    with open(ad, "w", encoding="utf-8") as f:
        json.dump(veri, f, ensure_ascii=False, indent=1)
        f.write("\n")


def ozet(dosya):
    h = hashlib.sha256()
    with open(dosya, "rb") as f:
        for p in iter(lambda: f.read(1 << 20), b""):
            h.update(p)
    return h.hexdigest()


def indir(url, dosya):
    with istek(url, kimlik=False) as c, open(dosya, "wb") as f:
        for p in iter(lambda: c.read(1 << 20), b""):
            f.write(p)


def kucult(kaynak, hedef):
    """Kare üretimi dosyalarını ayrı bir ZIP'e alır. Dosya düzeni tanınmazsa False döner."""
    with zipfile.ZipFile(kaynak) as z:
        adlar = [n for n in z.namelist() if not n.endswith("/")]
        kokler = sorted((n[: -len("dlssg_sm86.ini")] for n in adlar if n.lower().endswith("dlssg_sm86.ini")), key=len)
        kok = next((k for k in kokler if k + "version.dll" in adlar), None)
        if kok is None:
            return False
        sec = [(n, n[len(kok):]) for n in adlar if n.startswith(kok) and ISTENEN.match(n[len(kok):]) and ".." not in n]
        if not all(any(k.startswith(g) for _, k in sec) for g in GEREKLI):
            return False
        with zipfile.ZipFile(hedef, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as y:
            for n, k in sec:
                bilgi = zipfile.ZipInfo(k, (2020, 1, 1, 0, 0, 0))
                bilgi.compress_type = zipfile.ZIP_DEFLATED
                y.writestr(bilgi, z.read(n))
    return True


def mfgu_mu(kaynak):
    """MFG-Unlocker paketi: KareKat'ın kurduğu tek DLL içinde mi?"""
    with zipfile.ZipFile(kaynak) as z:
        return any(n.rsplit("/", 1)[-1].lower() == "mfgunlocker.dll" for n in z.namelist())


def surum_ac(etiket, notlar, baslik=None):
    try:
        return api(f"/repos/{BURASI}/releases/tags/{etiket}")
    except urllib.error.HTTPError as e:
        if e.code != 404:
            raise
    return api(f"/repos/{BURASI}/releases", {"tag_name": etiket, "name": baslik or etiket, "body": notlar, "make_latest": "false"})


def yukle(surum, dosya, ad, tur="application/zip"):
    for a in surum.get("assets", []):          # yarım kalmış eski deneme
        if a["name"] == ad:
            api(f"/repos/{BURASI}/releases/assets/{a['id']}", yontem="DELETE")
    with open(dosya, "rb") as f:
        veri = f.read()
    with istek(f"{YUKLE}/repos/{BURASI}/releases/{surum['id']}/assets?name={ad}", veri, tur, "POST") as c:
        return json.load(c)


def haber_ver(baslik, metin):
    try:
        for i in api(f"/repos/{BURASI}/issues?state=all&per_page=100"):
            if i["title"] == baslik:
                return
        api(f"/repos/{BURASI}/issues", {"title": baslik, "body": metin})
    except urllib.error.HTTPError as e:
        print("Bildirim açılamadı:", e)


def arsivle(k, durum, turkce, simdi):
    """Bir yapımcının sürümlerini arşivler, arşivlenemeyen sürüm sayısını döndürür."""
    mf = k["durum"] == "mfgu"
    liste = oku(k["liste"], {"yapimci": "acik", "surumler": []})
    bilinen = {s["etiket"]: s for s in liste["surumler"]}

    try:
        # Depo numarası ad değişse de aynı kalır.
        depo = api(f"/repositories/{durum['depo_no']}" if durum.get("depo_no") else f"/repos/{k['depo']}")
        if durum.get("ad") and durum["ad"] != depo["full_name"]:
            haber_ver(f"{k['ad']}: yapımcı deposunun adı değişti: {depo['full_name']}", f"Eski ad: {durum['ad']}\nYeni ad: {depo['full_name']}\n\nTakip sürüyor, bir şey yapman gerekmiyor.")
        durum["depo_no"], durum["ad"] = depo["id"], depo["full_name"]
        gelen, sayfa = [], 1
        while True:
            p = api(f"/repos/{depo['full_name']}/releases?per_page=100&page={sayfa}")
            gelen += p
            if len(p) < 100:
                break
            sayfa += 1
        liste["yapimci"] = durum["yapimci"] = "acik"
        durum.pop("kapali_deneme", None)
    except urllib.error.HTTPError as e:
        if e.code not in (404, 410, 451):
            raise
        # Geçici bir arıza olabilir: ancak üst üste 4 denemede (yaklaşık bir gün) kapalı sayılır.
        durum["kapali_deneme"] = durum.get("kapali_deneme", 0) + 1
        if durum["kapali_deneme"] >= 4:
            liste["yapimci"] = durum["yapimci"] = "kapali"
            haber_ver(f"{k['ad']}: yapımcının sayfası kapandı", "Yapımcının GitHub sayfasına bir gündür ulaşılamıyor. Buradaki sürümler duruyor ve KareKat bunları kullanmaya devam ediyor.")
        gelen = []

    hata = 0
    for r in sorted((x for x in gelen if not x.get("draft") and not (mf and x.get("prerelease"))), key=lambda x: x.get("published_at") or ""):
        zipler = [a for a in r.get("assets", []) if a["name"].lower().endswith(".zip")]
        if zipler:
            a = max(zipler, key=lambda x: (mf and bool(re.match(r"^MFGUnlocker-v?[\d.]+\.zip$", x["name"], re.I)), x["size"]))
        else:
            # Yapımcı eski sürümleri hazır ZIP olmadan yayımlamış: o sürümün depo içeriği saklanır.
            # Yeni bir sürümün ZIP'i birazdan eklenebilir, bu yüzden 2 gün beklenir.
            if (r.get("published_at") or "9999") > (simdi - datetime.timedelta(days=2)).strftime("%Y-%m-%dT%H:%M:%SZ"):
                continue
            a = {"name": f"depo-{r['tag_name']}.zip", "digest": "kaynak:" + r["tag_name"], "browser_download_url": f"https://github.com/{durum['ad']}/archive/refs/tags/{r['tag_name']}.zip"}
        parmak = a.get("digest") or f"{a['id']}:{a['size']}:{a.get('updated_at')}"
        etiket = re.sub(r"[^\w.\-+]", "-", re.sub(r"^v(?=\d)", "", r["tag_name"]) if mf else r["tag_name"])
        ayni = [s for s in bilinen.values() if s.get("kaynak_etiket") == r["tag_name"]]
        if any(s.get("parmak") == parmak for s in ayni):
            for s in ayni:
                s["notlar"] = (r.get("body") or s.get("notlar") or "")[:20000]
            continue
        if ayni:
            etiket = f"{etiket}+{simdi:%Y%m%d}"
        print("Arşivleniyor:", k["ad"], etiket)
        try:
            with tempfile.TemporaryDirectory() as t:
                tam, kucuk = os.path.join(t, "tam.zip"), os.path.join(t, "kucuk.zip")
                indir(a["browser_download_url"], tam)
                sha = ozet(tam)
                if (a.get("digest") or "").startswith("sha256:") and a["digest"][7:].lower() != sha:
                    raise RuntimeError("inen dosya yapımcının özetiyle eşleşmiyor")
                notlar = (r.get("body") or "")[:20000]
                kunye = f"Yapımcı: https://github.com/{durum['ad']}\nYayın tarihi: {(r.get('published_at') or '')[:10]}\nSHA-256: {sha}\n\n---\n\n{notlar}"
                s = surum_ac(k["on_ek"] + etiket, kunye, f"{k['ad']} {etiket}" if mf else None)
                y_tam = yukle(s, tam, re.sub(r"[^\w.\-]", "-", a["name"]))
                kayit = {"etiket": etiket, "kaynak_etiket": r["tag_name"], "tarih": (r.get("published_at") or "")[:10], "parmak": parmak,
                         "turkce": [], "uyari": None, "notlar": notlar,
                         "tam_zip": y_tam["browser_download_url"], "tam_sha256": sha}
                taninan = tuple(int(x) for x in (re.findall(r"\d+", etiket) + ["0"] * 3)[:3]) >= k["en_az"]
                if mf:
                    # Paket zaten küçük: aynı dosya KareKat'ın indireceği dosyadır, ikinci kopya saklanmaz.
                    if mfgu_mu(tam):
                        kayit.update(zip=y_tam["browser_download_url"], boyut=os.path.getsize(tam), sha256=sha)
                    elif taninan:
                        haber_ver(f"MFG-Unlocker {etiket}: dosya düzeni tanınmadı", "Yapımcı dosya adını değiştirmiş görünüyor. Sürüm saklandı, KareKat önceki sürümle çalışmaya devam ediyor.")
                elif kucult(tam, kucuk):
                    y = yukle(s, kucuk, f"karekat-{etiket.replace('+', '-')}.zip")
                    kayit.update(zip=y["browser_download_url"], boyut=os.path.getsize(kucuk), sha256=ozet(kucuk))
                elif taninan:
                    haber_ver(f"{etiket}: dosya düzeni tanınmadı", "Yapımcı dosya adlarını ya da klasörleri değiştirmiş görünüyor. Sürüm saklandı. KareKat onu \"Dosya düzeni değişmiş\" diye gösterir ve kendiliğinden kurmaz; denemek isteyen kendisi seçer.")
                bilinen[etiket] = kayit
        except Exception as e:                  # bir sürümdeki sorun ötekileri durdurmasın
            hata += 1
            print(f"::warning::{etiket} arşivlenemedi: {e}")
        yaz(k["liste"], {**liste, "surumler": sirala(bilinen)})

    # turkce.json'a sonradan yazılan Türkçe notlar da listeye girsin.
    for s in bilinen.values():
        t = turkce.get(k["on_ek"] + s["etiket"]) or (None if mf else turkce.get(s.get("kaynak_etiket")))
        if t:
            s["turkce"], s["uyari"] = t.get("maddeler", []), t.get("uyari")
    yaz(k["liste"], {**liste, "surumler": sirala(bilinen)})
    print(f"{k['ad']}: arşivde {len(bilinen)} sürüm var, yapımcı sayfası: {liste['yapimci']}")
    return hata


def icindekiler(dosya, ad):
    """Paketin içindeki dosya adları. Okunamıyorsa None: içi bilinmeyen paket saklanmaz."""
    if ad.lower().endswith(".zip"):
        with zipfile.ZipFile(dosya) as z:
            return z.namelist()
    if ad.lower().endswith(".7z"):
        p = shutil.which("7z") or shutil.which("7zz") or shutil.which("7za")
        if not p:
            return None
        c = subprocess.run([p, "l", "-slt", "-ba", dosya], capture_output=True, text=True, timeout=300)
        return [x[7:].strip() for x in c.stdout.splitlines() if x.startswith("Path = ")] if c.returncode == 0 else None
    return [ad]


def acik_arsivle(k, durum, simdi):
    """Açık lisanslı bir projenin son sürümünü yapımcısının adı, lisansı ve kaynak koduyla saklar."""
    d = durum.setdefault("acik", {}).setdefault(k["ad"], {"depo": k["depo"], "lisans": k["lisans"], "surumler": []})
    depo = api(f"/repositories/{d['depo_no']}" if d.get("depo_no") else f"/repos/{k['depo']}")
    d["depo_no"], d["depo"] = depo["id"], depo["full_name"]
    lisans = base64.b64decode(api(f"/repos/{d['depo']}/license")["content"]).decode("utf-8", "replace")
    if k["metin"].lower() not in " ".join(lisans.lower().split()):
        haber_ver(f"{k['ad']}: lisans değişmiş olabilir", f"https://github.com/{d['depo']} lisans dosyasında \"{k['metin']}\" bulunamadı. Yeni sürümleri saklanmadı, eskiler duruyor.")
        return
    gelen = [x for x in api(f"/repos/{d['depo']}/releases?per_page=30") if not x.get("draft") and (k.get("gunluk") or not x.get("prerelease")) and any(re.search(k["sec"], a["name"], re.I) for a in x.get("assets", []))]
    if not gelen:
        print(f"{k['ad']}: uygun dosyası olan sürüm yok")
        return
    r = max(gelen, key=lambda x: x.get("published_at") or "")
    if k.get("gunluk"):
        son = max((s["saklandi"] for s in d["surumler"]), default="")
        if son > (simdi - datetime.timedelta(days=30)).strftime("%Y-%m-%d"):
            return
    if any(s["etiket"] == r["tag_name"] for s in d["surumler"]) and not k.get("gunluk"):
        return
    etiket = re.sub(r"[^\w.\-+]", "-", f"acik-{k['ad'].lower()}-{r['tag_name']}") + (f"+{simdi:%Y%m%d}" if k.get("gunluk") else "")
    print("Arşivleniyor:", etiket)
    with tempfile.TemporaryDirectory() as t:
        dosyalar, atlanan = [], []
        for a in r["assets"]:
            if not re.search(k["sec"], a["name"], re.I):
                continue
            yol = os.path.join(t, re.sub(r"[^\w.\-]", "-", a["name"]))
            if a.get("size", 0) > 400 << 20:
                atlanan.append(a["name"])
                continue
            indir(a["browser_download_url"], yol)
            sha = ozet(yol)
            if (a.get("digest") or "").startswith("sha256:") and a["digest"][7:].lower() != sha:
                raise RuntimeError(a["name"] + " yapımcının özetiyle eşleşmiyor")
            ic = icindekiler(yol, a["name"])
            if ic is None or any(YASAK.match(re.split(r"[\\/]", n)[-1]) for n in ic):
                atlanan.append(a["name"])
                continue
            dosyalar.append((yol, sha))
        kaynak = os.path.join(t, f"kaynak-kod-{re.sub(r'[^A-Za-z0-9_.-]', '-', r['tag_name'])}.zip")
        indir(f"https://github.com/{d['depo']}/archive/refs/tags/{r['tag_name']}.zip", kaynak)
        dosyalar.append((kaynak, ozet(kaynak)))
        kunye = (f"Bu bir yedektir, KareKat'a ait değildir.\n\nYapımcı: https://github.com/{d['depo']}\nLisans: {k['lisans']} (metni kaynak kod ZIP'inin içinde)\n"
                 f"Yayın tarihi: {(r.get('published_at') or '')[:10]}\n\n" + "\n".join(f"SHA-256 {os.path.basename(y)}: {h}" for y, h in dosyalar)
                 + ("\n\nNVIDIA dosyası içerdiği ya da içi okunamadığı için saklanmayanlar: " + ", ".join(atlanan) if atlanan else "") + f"\n\n---\n\n{(r.get('body') or '')[:15000]}")
        s = surum_ac(etiket, kunye, f"{k['ad']} {r['tag_name']} (yedek)")
        kayit = [{"ad": os.path.basename(y), "sha256": h, "adres": yukle(s, y, os.path.basename(y), "application/octet-stream")["browser_download_url"]} for y, h in dosyalar]
        d["surumler"].append({"etiket": r["tag_name"], "tarih": (r.get("published_at") or "")[:10], "saklandi": simdi.strftime("%Y-%m-%d"), "dosyalar": kayit, "atlanan": atlanan})
    print(f"{k['ad']}: {r['tag_name']} saklandı, {len(kayit)} dosya" + (f", atlanan: {atlanan}" if atlanan else ""))


def sabit_arsivle(k, durum, simdi):
    """KareKat'ın kullandığı sürümü ve kaynak kodunu bir kez saklar."""
    d = durum.setdefault("sabit", {})
    if k["etiket"] in d:
        return
    lisans = base64.b64decode(api(f"/repos/{k['depo']}/license")["content"]).decode("utf-8", "replace")
    if k["metin"].lower() not in " ".join(lisans.lower().split()):
        raise RuntimeError("lisans metni tanınmadı")
    commit = api(f"/repos/{k['depo']}/commits/{k['kaynak']}")["sha"]
    with tempfile.TemporaryDirectory() as t:
        dosya = os.path.join(t, k["adres"].rsplit("/", 1)[-1])
        indir(k["adres"], dosya)
        if ozet(dosya) != k["sha256"]:
            raise RuntimeError("dosya beklenen özetle eşleşmiyor")
        ic = icindekiler(dosya, os.path.basename(dosya))
        if ic is None or any(YASAK.match(re.split(r"[\\/]", n)[-1]) for n in ic):
            raise RuntimeError("NVIDIA dosyası var ya da içi okunamadı")
        kaynak = os.path.join(t, f"kaynak-kod-{commit[:8]}.zip")
        indir(f"https://github.com/{k['depo']}/archive/{commit}.zip", kaynak)
        l = [(dosya, k["sha256"]), (kaynak, ozet(kaynak))]
        kunye = (f"Bu bir yedektir, KareKat'a ait değildir.\n\nYapımcı: https://github.com/{k['depo']}\nLisans: {k['lisans']} (metni kaynak kod ZIP'inin içinde)\n"
                 f"Kaynak kod: {commit}\nAlındığı yer: {k['adres']}\n\n" + "\n".join(f"SHA-256 {os.path.basename(y)}: {h}" for y, h in l))
        s = surum_ac(k["etiket"], kunye, f"{k['ad']} (KareKat'ın kullandığı sürüm, yedek)")
        d[k["etiket"]] = {"saklandi": simdi.strftime("%Y-%m-%d"), "dosyalar": [{"ad": os.path.basename(y), "sha256": h, "adres": yukle(s, y, os.path.basename(y), "application/octet-stream")["browser_download_url"]} for y, h in l]}
    print(f"{k['ad']}: {k['etiket']} saklandı")


def cift_arsivle(turkce, simdi):
    """OptiScaler sürümlerini iki dosyasıyla ve kaynak kodlarıyla saklar. Var olan kayda dokunulmaz, yalnızca Türkçe notu yenilenir."""
    liste = oku("mfgu.json", {"yapimci": "acik", "surumler": []})
    l = liste.setdefault("optiscaler", [])
    for r in sorted(api(f"/repos/{CIFT['derleme']}/releases?per_page=15"), key=lambda x: x.get("published_at") or ""):
        m = re.fullmatch(r"mfgunlocker-v(\d+)\.(\d+)\.(\d+)", r["tag_name"])
        gun = re.search(r"nightly-(20\d{6})", r.get("body") or "")
        if not m or not gun or tuple(map(int, m.groups())) < CIFT["en_az"] or r.get("draft") or r.get("prerelease") or any(x["dll"]["etiket"] == r["tag_name"] for x in l):
            continue
        dll = next((a for a in r["assets"] if a["name"] == "OptiScaler.dll" and (a.get("digest") or "").startswith("sha256:")), None)
        g = api(f"/repos/{CIFT['gecelik']}/releases/tags/nightly-{gun[1]}")
        paket = next((a for a in g["assets"] if re.fullmatch(r"OptiScaler_v1\d\.[\w.\-]*?_20\d{6}_\w+\.7z", a["name"]) and (a.get("digest") or "").startswith("sha256:")), None)
        if not dll or not paket:
            continue
        for depo in (CIFT["derleme"], CIFT["kod"]):
            lisans = base64.b64decode(api(f"/repos/{depo}/license")["content"]).decode("utf-8", "replace")
            if CIFT["metin"].lower() not in " ".join(lisans.lower().split()):
                raise RuntimeError(depo + " lisans metni tanınmadı")
        etiket = "10.0-" + gun[1]
        if any(x["etiket"] == etiket for x in l):
            etiket += "+" + ".".join(m.groups())
        print("Arşivleniyor: OptiScaler", etiket)
        with tempfile.TemporaryDirectory() as t:
            dosya = []
            for a in (paket, dll):
                yol = os.path.join(t, a["name"])
                indir(a["browser_download_url"], yol)
                if ozet(yol) != a["digest"][7:].lower():
                    raise RuntimeError(a["name"] + " yapımcının özetiyle eşleşmiyor")
                ic = icindekiler(yol, a["name"])
                if ic is None or any(YASAK.match(re.split(r"[\\/]", n)[-1]) for n in ic):
                    raise RuntimeError(a["name"] + ": NVIDIA dosyası var ya da içi okunamadı")
                dosya.append(yol)
            for depo, kaynak in ((CIFT["kod"], paket["name"].rsplit("_", 1)[-1][:-3]), (CIFT["derleme"], r["tag_name"])):
                commit = api(f"/repos/{depo}/commits/{kaynak}")["sha"]
                yol = os.path.join(t, f"kaynak-kod-{depo.split('/')[0]}-{commit[:8]}.zip")
                indir(f"https://github.com/{depo}/archive/{commit}.zip", yol)
                dosya.append(yol)
            kunye = (f"Bu bir yedektir, KareKat'a ait değildir.\n\nYapımcılar: https://github.com/{CIFT['kod']} ve https://github.com/{CIFT['derleme']}\nLisans: GPL-3.0 (metni kaynak kod ZIP'lerinin içinde)\n\n"
                     + "\n".join(f"SHA-256 {os.path.basename(y)}: {ozet(y)}" for y in dosya))
            s = surum_ac("opti-" + etiket, kunye, f"OptiScaler {etiket} (yedek)")
            url = [yukle(s, y, os.path.basename(y), "application/octet-stream")["browser_download_url"] for y in dosya]
        parca = lambda a, u: {"adres": a["browser_download_url"], "yedek": u, "boyut": a["size"], "sha256": a["digest"][7:]}
        l.append({"etiket": etiket, "tarih": (r.get("published_at") or "")[:10], "notlar": (r.get("body") or "")[:15000], "turkce": [], "uyari": None,
                  "paket": parca(paket, url[0]), "dll": {"etiket": r["tag_name"], **parca(dll, url[1])}})
    for x in l:
        n = turkce.get("opti-" + x["etiket"])
        if n:
            x["turkce"], x["uyari"] = n.get("maddeler", []), n.get("uyari")
    l.sort(key=lambda x: (x["tarih"], x["etiket"]), reverse=True)
    yaz("mfgu.json", liste)
    print(f"OptiScaler: arşivde {len(l)} sürüm var")


def main():
    durum = oku("durum.json", {})
    turkce = oku("turkce.json", {})
    simdi = datetime.datetime.now(datetime.timezone.utc)
    hata = 0
    for k in KAYNAKLAR:
        d = durum if k["durum"] is None else durum.setdefault(k["durum"], {})
        try:
            hata += arsivle(k, d, turkce, simdi)
        except Exception as e:                  # bir yapımcıdaki sorun ötekini durdurmasın
            hata += 1
            print(f"::warning::{k['ad']} denetlenemedi: {e}")
    for k in ACIK:
        try:
            acik_arsivle(k, durum, simdi)
        except Exception as e:                  # ek yedekler asıl arşivi durdurmasın
            print(f"::warning::{k['ad']} yedeklenemedi: {e}")
    for k in SABIT:
        try:
            sabit_arsivle(k, durum, simdi)
        except Exception as e:
            print(f"::warning::{k['ad']} yedeklenemedi: {e}")
    try:
        cift_arsivle(turkce, simdi)
    except Exception as e:
        print(f"::warning::OptiScaler sürümleri yedeklenemedi: {e}")
    # GitHub 60 gün hareketsiz depoda zamanlanmış işleri durdurur; ayda bir tarih yazmak bunu önler.
    durum["son_hareket"] = simdi.strftime("%Y-%m")
    yaz("durum.json", durum)
    return 1 if hata else 0


def sirala(b):
    return sorted(b.values(), key=lambda s: (s.get("tarih") or "", s["etiket"]), reverse=True)


if __name__ == "__main__":
    sys.exit(main())
