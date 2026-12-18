"""C++ Patikası çalışma arayüzü: solda görev, sağda kod, altta test çıktısı.

Başlatmak:  python arayuz/sunucu.py        (tarayıcı kendiliğinden açılır)
Yalnızca bu bilgisayardan erişilir (127.0.0.1). Kod derleme işini kontrol.ps1 yapar.
"""

from __future__ import annotations

import json
import re
from datetime import datetime
import subprocess
import sys
import threading
import webbrowser
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

KOK = Path(__file__).resolve().parent.parent
ODEVLER = KOK / "odevler"
SORULAR = KOK / "sorular"
ARAYUZ = Path(__file__).resolve().parent
PORT = 8790
KAZANIM = KOK / "kazanimlar.json"   # her ödevin kazanımları (sabit)
ILERLEME = KOK / "ilerleme.json"    # senin ilerlemen: yeşil olan testler, işaretlenen kazanımlar, notlar

# Arayüzden düzenlenebilen dosyalar (başka dosyaya yazılamaz)
DUZENLENEBILIR = ("cozum.cpp", "cozum.hpp", "test.cpp")
ODEV_ADI = re.compile(r"^\d{2}$")

calisma_kilidi = threading.Lock()
ilerleme_kilidi = threading.Lock()


def kazanimlar() -> dict:
    return json.loads(oku(KAZANIM) or "{}")


def ilerleme_oku() -> dict:
    return json.loads(oku(ILERLEME) or "{}")


def ilerleme_guncelle(no: str, **alanlar) -> dict:
    with ilerleme_kilidi:
        veri = ilerleme_oku()
        kayit = veri.setdefault(no, {})
        kayit.update(alanlar)
        ILERLEME.write_text(json.dumps(veri, ensure_ascii=False, indent=2) + "\n",
                            encoding="utf-8", newline="\n")
        return kayit


def odev_klasoru(no: str) -> Path | None:
    if not ODEV_ADI.match(no):
        return None
    klasor = ODEVLER / f"odev{no}"
    return klasor if klasor.is_dir() else None


def oku(yol: Path) -> str:
    return yol.read_text(encoding="utf-8") if yol.exists() else ""


def odev_listesi() -> list[dict]:
    liste = []
    for k in sorted(ODEVLER.glob("odev[0-9][0-9]")):
        no = k.name[4:]
        ilk = oku(k / "GOREV.md").splitlines()[:1]
        baslik = ilk[0].lstrip("# ").strip() if ilk else k.name
        liste.append({"no": no, "baslik": baslik})
    return liste


def odev_icerigi(no: str) -> dict | None:
    k = odev_klasoru(no)
    if k is None:
        return None
    gun = (int(no) + 4) // 5          # 1 haftalık kamp: günde 5 ödev (01-05 -> gün 1)
    kart_no = f"{(int(no) + 1) // 2:02d}"  # her kart 2 ödevi kapsar (01-02 -> kart 01)
    kart_yolu = SORULAR / f"kart{kart_no}.json"
    yardimcilar = {
        p.name: oku(p)
        for p in sorted(k.glob("*.hpp"))
        if p.name != "cozum.hpp"
    }
    return {
        "no": no,
        "gun": gun,
        "gorev": oku(k / "GOREV.md"),
        "kart": json.loads(oku(kart_yolu)) if kart_yolu.exists() else None,
        "kart_no": kart_no,
        "kart_sonuc": ilerleme_oku().get(f"kart{kart_no}", {}),
        "dosyalar": {ad: oku(k / ad) for ad in DUZENLENEBILIR},
        "yardimcilar": yardimcilar,  # goruntu.hpp, tespit.hpp gibi salt okunur başlıklar
        "kazanim": kazanimlar().get(no, {}),
        "quiz": (json.loads(oku(KOK / "quizler.json")) if (KOK / "quizler.json").exists() else {}).get(no, []),
        "ilerleme": ilerleme_oku().get(no, {}),
    }


def patika() -> dict:
    hazir = {o["no"]: o["baslik"] for o in odev_listesi()}
    return {"kazanimlar": kazanimlar(), "ilerleme": ilerleme_oku(), "hazir": hazir}


def kaydet(no: str, dosyalar: dict) -> list[str]:
    k = odev_klasoru(no)
    if k is None:
        raise ValueError("ödev bulunamadı")
    yazilan = []
    for ad, icerik in dosyalar.items():
        if ad not in DUZENLENEBILIR or not isinstance(icerik, str):
            raise ValueError(f"bu dosyaya yazılamaz: {ad}")
        hedef = k / ad
        if oku(hedef) != icerik:
            hedef.write_text(icerik, encoding="utf-8", newline="\n")
            yazilan.append(ad)
    return yazilan


def calistir(no: str) -> dict:
    if odev_klasoru(no) is None:
        raise ValueError("ödev bulunamadı")
    komut = (
        "[Console]::OutputEncoding = [System.Text.Encoding]::UTF8; "
        f"& '{KOK / 'kontrol.ps1'}' {no}; exit $LASTEXITCODE"
    )
    with calisma_kilidi:  # aynı anda iki derleme olmasın
        sonuc = subprocess.run(
            ["powershell", "-NoProfile", "-ExecutionPolicy", "Bypass", "-Command", komut],
            cwd=KOK,
            capture_output=True,
            timeout=600,
        )
    cikti = sonuc.stdout + sonuc.stderr
    try:
        metin = cikti.decode("utf-8")
    except UnicodeDecodeError:
        metin = cikti.decode("cp857", errors="replace")  # Türkçe konsol kod sayfası
    simdi = datetime.now().isoformat(timespec="minutes")
    m = re.search(r"(\d+)/(\d+) kontrol geçti", metin)
    alanlar = {"son_calisma": simdi, "son_sonuc": f"{m.group(1)}/{m.group(2)}" if m else "derleme hatası"}
    if sonuc.returncode == 0:
        onceki = ilerleme_oku().get(no, {})
        alanlar["yesil"] = onceki.get("yesil") or simdi  # ilk yeşil olduğu an
    kayit = ilerleme_guncelle(no, **alanlar)
    return {"kod": sonuc.returncode, "cikti": metin, "ilerleme": kayit}


class Isleyici(BaseHTTPRequestHandler):
    def log_message(self, *_):  # konsolu her istekle doldurma
        pass

    def _gonder(self, durum: int, govde: bytes, tur: str) -> None:
        self.send_response(durum)
        self.send_header("Content-Type", tur)
        self.send_header("Content-Length", str(len(govde)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(govde)

    def _json(self, veri, durum: int = 200) -> None:
        self._gonder(durum, json.dumps(veri, ensure_ascii=False).encode("utf-8"),
                     "application/json; charset=utf-8")

    def do_GET(self) -> None:
        yol = self.path.split("?")[0]
        if yol in ("/", "/index.html"):
            self._gonder(200, (ARAYUZ / "index.html").read_bytes(), "text/html; charset=utf-8")
        elif yol == "/api/odevler":
            self._json(odev_listesi())
        elif yol == "/api/patika":
            self._json(patika())
        elif m := re.fullmatch(r"/gorsel/([a-z0-9_]+)\.svg", yol):
            dosya = SORULAR / "gorsel" / f"{m.group(1)}.svg"
            if dosya.exists():
                self._gonder(200, dosya.read_bytes(), "image/svg+xml")
            else:
                self._json({"hata": "yok"}, 404)
        elif m := re.fullmatch(r"/api/odev/(\d{2})", yol):
            icerik = odev_icerigi(m.group(1))
            self._json(icerik) if icerik else self._json({"hata": "yok"}, 404)
        else:
            self._json({"hata": "yok"}, 404)

    def do_POST(self) -> None:
        # Yalnız bu sayfadan gelen istekler (başka sitenin bu adrese istek atmasını engeller)
        if self.headers.get("X-Patika") != "1":
            self._json({"hata": "izin yok"}, 403)
            return
        uzunluk = int(self.headers.get("Content-Length") or 0)
        try:
            veri = json.loads(self.rfile.read(uzunluk) or b"{}")
        except json.JSONDecodeError:
            self._json({"hata": "geçersiz istek"}, 400)
            return
        try:
            if m := re.fullmatch(r"/api/odev/(\d{2})/kaydet", self.path):
                self._json({"yazilan": kaydet(m.group(1), veri.get("dosyalar", {}))})
            elif m := re.fullmatch(r"/api/odev/(\d{2})/ilerleme", self.path):
                no = m.group(1)
                toplam = len(kazanimlar().get(no, {}).get("kazanimlar", []))
                isaretli = sorted({int(i) for i in veri.get("isaretli", []) if 0 <= int(i) < toplam})
                notu = str(veri.get("not", ""))[:4000]
                self._json(ilerleme_guncelle(no, **{"isaretli": isaretli, "not": notu}))
            elif m := re.fullmatch(r"/api/kart/(\d{2})/sonuc", self.path):
                sonuc = {str(int(k)): bool(v) for k, v in dict(veri.get("sonuc", {})).items() if 0 <= int(k) < 20}
                simdi = datetime.now().isoformat(timespec="minutes")
                self._json(ilerleme_guncelle(f"kart{m.group(1)}", sonuc=sonuc, tarih=simdi))
            elif m := re.fullmatch(r"/api/odev/(\d{2})/calistir", self.path):
                no = m.group(1)
                kaydet(no, veri.get("dosyalar", {}))
                self._json(calistir(no))
            else:
                self._json({"hata": "yok"}, 404)
        except ValueError as e:
            self._json({"hata": str(e)}, 400)
        except subprocess.TimeoutExpired:
            self._json({"kod": -1, "cikti": "Süre doldu (10 dk). Sonsuz döngü olabilir mi?"})


def main() -> None:
    port = PORT
    if "--port" in sys.argv:
        port = int(sys.argv[sys.argv.index("--port") + 1])
    sunucu = ThreadingHTTPServer(("127.0.0.1", port), Isleyici)
    adres = f"http://127.0.0.1:{port}/"
    print(f"C++ Patikası arayüzü: {adres}   (kapatmak için Ctrl+C)")
    if "--tarayicisiz" not in sys.argv:
        threading.Timer(0.6, lambda: webbrowser.open(adres)).start()
    try:
        sunucu.serve_forever()
    except KeyboardInterrupt:
        pass


if __name__ == "__main__":
    main()
