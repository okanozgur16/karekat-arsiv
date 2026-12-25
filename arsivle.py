#!/usr/bin/env python3
"""Yapımcıların her sürümünü bu depoya kopyalar ve KareKat'ın okuduğu listeleri yazar.

İki mod izlenir: SM86 (surumler.json) ve MFG-Unlocker (mfgu.json).

- Yeni sürüm: yapımcının ZIP'i olduğu gibi saklanır. SM86'da ayrıca yalnızca kare üretimi dosyalarını içeren küçük bir ZIP yapılır.
- Yapımcı bir sürümü ya da sayfasını silerse buradaki kopyaya dokunulmaz.
- Yapımcı aynı sürüm adıyla farklı dosya yüklerse eskisi silinmez, yenisi "+tarih" ekiyle ayrıca saklanır.
- Yapımcı deposunun adını değiştirirse depo numarasıyla takip edilir.
İndirilen dosyalar çalıştırılmaz.
"""
import datetime, hashlib, io, json, os, re, sys, tempfile, urllib.error, urllib.request, zipfile

API = os.environ.get("GITHUB_API_URL", "https://api.github.com")
YUKLE = os.environ.get("KAREKAT_UPLOAD_URL", "https://uploads.github.com")
BURASI = os.environ["GITHUB_REPOSITORY"]
TOKEN = os.environ.get("GITHUB_TOKEN", "")
KAYNAKLAR = [
    {"ad": "SM86", "depo": "sdli1995/dlssg_for_sm86", "liste": "surumler.json", "durum": None, "on_ek": "", "en_az": (0, 4, 0)},
    # Etiketler "mfgu-1.8.1" biçiminde: iki modun sürüm adları bu depoda karışmasın.
    {"ad": "MFG-Unlocker", "depo": "dashdogy/MFG-Unlocker", "liste": "mfgu.json", "durum": "mfgu", "on_ek": "mfgu-", "en_az": (1, 8, 0)},
]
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


def yukle(surum, dosya, ad):
    for a in surum.get("assets", []):          # yarım kalmış eski deneme
        if a["name"] == ad:
            api(f"/repos/{BURASI}/releases/assets/{a['id']}", yontem="DELETE")
    with open(dosya, "rb") as f:
        veri = f.read()
    with istek(f"{YUKLE}/repos/{BURASI}/releases/{surum['id']}/assets?name={ad}", veri, "application/zip", "POST") as c:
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
    # GitHub 60 gün hareketsiz depoda zamanlanmış işleri durdurur; ayda bir tarih yazmak bunu önler.
    durum["son_hareket"] = simdi.strftime("%Y-%m")
    yaz("durum.json", durum)
    return 1 if hata else 0


def sirala(b):
    return sorted(b.values(), key=lambda s: (s.get("tarih") or "", s["etiket"]), reverse=True)


if __name__ == "__main__":
    sys.exit(main())
