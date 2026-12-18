"""Dil kartlarındaki çizimleri (SVG) üretir.  Çalıştır:  python sorular/gorsel_uret.py"""

from pathlib import Path
from xml.sax.saxutils import escape

CIKTI = Path(__file__).resolve().parent / "gorsel"

PANEL, CIZGI, YAZI, SOLUK = "#1c2130", "#3a4358", "#d8dce6", "#8a93a6"
MAVI, YESIL, KIRMIZI, SARI, MOR = "#7aa2f7", "#5fd38d", "#f7768e", "#e0af68", "#bb9af7"
YAZI_TIPI = "Segoe UI, system-ui, sans-serif"
KOD_TIPI = "Cascadia Mono, Consolas, monospace"


class Cizim:
    def __init__(self, gen, yuk):
        self.gen, self.yuk, self.parcalar, self.oklar = gen, yuk, [], set()

    def kutu(self, x, y, w, h, metin="", renk=CIZGI, dolgu=PANEL, yazi=YAZI, kod=False,
             boyut=13, kesik=False, kalin=False):
        k = ' stroke-dasharray="5 4"' if kesik else ""
        self.parcalar.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="6" fill="{dolgu}" '
                             f'stroke="{renk}" stroke-width="1.5"{k}/>')
        if metin:
            satirlar = metin.split("\n")
            for i, s in enumerate(satirlar):
                yy = y + h / 2 + (i - (len(satirlar) - 1) / 2) * (boyut + 3)
                self.yazi(x + w / 2, yy, s, yazi, boyut, kod=kod, kalin=kalin)

    def yazi(self, x, y, metin, renk=YAZI, boyut=13, orta=True, kod=False, kalin=False):
        hiza = "middle" if orta else "start"
        tip = KOD_TIPI if kod else YAZI_TIPI
        agirlik = ' font-weight="600"' if kalin else ""
        self.parcalar.append(f'<text x="{x}" y="{y}" fill="{renk}" font-size="{boyut}" font-family="{tip}" '
                             f'text-anchor="{hiza}" dominant-baseline="middle"{agirlik}>{escape(metin)}</text>')

    def ok(self, x1, y1, x2, y2, renk=MAVI, kesik=False, egri=0):
        self.oklar.add(renk)
        k = ' stroke-dasharray="5 4"' if kesik else ""
        uc = f'marker-end="url(#ok{renk[1:]})"'
        if egri:
            mx, my = (x1 + x2) / 2, min(y1, y2) - egri
            self.parcalar.append(f'<path d="M{x1},{y1} Q{mx},{my} {x2},{y2}" fill="none" stroke="{renk}" '
                                 f'stroke-width="1.8"{k} {uc}/>')
        else:
            self.parcalar.append(f'<line x1="{x1}" y1="{y1}" x2="{x2}" y2="{y2}" stroke="{renk}" '
                                 f'stroke-width="1.8"{k} {uc}/>')

    def cizgi(self, x1, y1, x2, y2, renk=CIZGI, kesik=False):
        k = ' stroke-dasharray="4 4"' if kesik else ""
        self.parcalar.append(f'<line x1="{x1}" y1="{y1}" x2="{x2}" y2="{y2}" stroke="{renk}" stroke-width="1.5"{k}/>')

    def daire(self, x, y, r, metin, renk=MAVI):
        self.parcalar.append(f'<circle cx="{x}" cy="{y}" r="{r}" fill="{PANEL}" stroke="{renk}" stroke-width="1.5"/>')
        self.yazi(x, y, metin, YAZI, 13, kod=True)

    def ham(self, parca):
        self.parcalar.append(parca)

    def egri(self, noktalar, renk, dolgu="none", kalinlik=2):
        d = "M" + " L".join(f"{x:.1f},{y:.1f}" for x, y in noktalar)
        self.parcalar.append(f'<path d="{d}" fill="{dolgu}" stroke="{renk}" stroke-width="{kalinlik}"/>')

    def carpi(self, x, y, w, h, renk=KIRMIZI):
        self.cizgi(x, y, x + w, y + h, renk)
        self.cizgi(x + w, y, x, y + h, renk)

    def kaydet(self, ad):
        tanimlar = "".join(
            f'<marker id="ok{r[1:]}" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" '
            f'orient="auto-start-reverse"><path d="M0,0 L10,5 L0,10 z" fill="{r}"/></marker>'
            for r in sorted(self.oklar))
        svg = (f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {self.gen} {self.yuk}" '
               f'width="{self.gen}" height="{self.yuk}"><defs>{tanimlar}</defs>' + "".join(self.parcalar) + "</svg>")
        (CIKTI / f"{ad}.svg").write_text(svg, encoding="utf-8")


def hucreler(c, x, y, degerler, w=44, h=36, bosluk=6, renk=CIZGI, dolgu=PANEL, bos_kesik=True):
    for i, d in enumerate(degerler):
        bos = d is None
        c.kutu(x + i * (w + bosluk), y, w, h, "" if bos else str(d), renk, dolgu, kod=True,
               kesik=bos and bos_kesik)


# ---------------------------------------------------------------- Kart 01
def kart01():
    c = Cizim(560, 235)  # array vs vector
    c.yazi(140, 20, "std::array<int, 4>", MAVI, 14, kod=True, kalin=True)
    c.kutu(20, 38, 240, 82, kesik=True, dolgu="none")
    c.yazi(140, 52, "nesnenin kendisi", SOLUK, 11)
    hucreler(c, 38, 70, [7, 1, 4, 9], w=46)
    c.yazi(140, 145, "Elemanlar nesnenin içinde.", YAZI, 12.5)
    c.yazi(140, 163, "Boyut derlerken sabit, ek bellek yok.", SOLUK, 12.5)
    c.yazi(420, 20, "std::vector<int>", YESIL, 14, kod=True, kalin=True)
    c.kutu(300, 38, 240, 82, kesik=True, dolgu="none")
    c.yazi(420, 52, "nesnenin kendisi (küçük)", SOLUK, 11)
    c.kutu(312, 68, 70, 38, "veri*", SARI, kod=True)
    c.kutu(388, 68, 70, 38, "size 4", kod=True)
    c.kutu(464, 68, 66, 38, "cap 8", kod=True)
    c.ok(347, 106, 347, 168, SARI)
    c.yazi(420, 150, "öbek (heap)", SOLUK, 11)
    hucreler(c, 300, 170, [7, 1, 4, 9, None, None, None, None], w=26, h=30, bosluk=4)
    c.yazi(420, 222, "Elemanlar öbekte, gerekince büyür.", YAZI, 12.5)
    c.kaydet("kart01_1")

    c = Cizim(560, 190)  # size vs capacity
    hucreler(c, 30, 55, [3, 8, 1, 6, 2, None, None, None], w=54, h=40, bosluk=6)
    c.cizgi(30, 40, 324, 40, YESIL)
    c.yazi(177, 28, "size() = 5  (içindeki eleman)", YESIL, 13, kalin=True)
    c.cizgi(30, 108, 504, 108, MAVI)
    c.yazi(267, 122, "capacity() = 8  (yer açmadan sığan)", MAVI, 13, kalin=True)
    c.yazi(280, 155, "9. eleman gelince: 16'lık yeni blok ayrılır → 8 eleman oraya taşınır → eski blok bırakılır", SOLUK, 12)
    c.yazi(280, 175, "Bu pahalı ama seyrek. reserve(n) ile baştan önlenir.", SOLUK, 12)
    c.kaydet("kart01_2")

    c = Cizim(560, 185)  # at vs []
    for i, d in enumerate([10, 20, 30, 40]):
        c.yazi(57 + i * 60, 42, str(i), SOLUK, 11, kod=True)
        c.kutu(30 + i * 60, 52, 54, 40, str(d), kod=True)
    c.yazi(57 + 5 * 60, 42, "5", KIRMIZI, 11, kod=True)
    c.kutu(30 + 5 * 60, 52, 54, 40, "?", KIRMIZI, "none", KIRMIZI, kod=True, kesik=True)
    c.yazi(258, 72, "…", SOLUK)
    c.yazi(30, 125, "v.at(5)  → std::out_of_range fırlatır. Yakalanabilir, güvenli.", YESIL, 13, orta=False, kod=True)
    c.yazi(30, 155, "v[5]     → kontrol yok: rastgele bellek okunur (tanımsız davranış).", KIRMIZI, 13, orta=False, kod=True)
    c.kaydet("kart01_3")

    c = Cizim(560, 215)  # referans vs işaretçi
    c.yazi(130, 20, "Referans", MAVI, 14, kalin=True)
    c.yazi(130, 42, "int x = 5;   int& r = x;", SOLUK, 12, kod=True)
    c.kutu(80, 90, 100, 52, "5", kod=True, boyut=16)
    c.kutu(72, 64, 34, 22, "x", MAVI, "#24304a", kod=True)
    c.kutu(154, 64, 34, 22, "r", SARI, "#3a3020", kod=True)
    c.yazi(130, 168, "Aynı kutunun iki adı.", YAZI, 12.5)
    c.yazi(130, 186, "Null olamaz, başkasına bağlanamaz.", SOLUK, 12)
    c.yazi(420, 20, "İşaretçi", YESIL, 14, kalin=True)
    c.yazi(420, 42, "int x = 5;   int* p = &x;", SOLUK, 12, kod=True)
    c.kutu(450, 90, 90, 52, "5", kod=True, boyut=16)
    c.kutu(470, 64, 34, 22, "x", MAVI, "#24304a", kod=True)
    c.kutu(300, 96, 100, 40, "p: adres", YESIL, kod=True)
    c.ok(400, 116, 448, 116, YESIL)
    c.yazi(420, 168, "Ayrı bir kutu, içinde adres var.", YAZI, 12.5)
    c.yazi(420, 186, "nullptr olabilir, başka yeri gösterebilir.", SOLUK, 12)
    c.kaydet("kart01_4")

    c = Cizim(560, 165)  # işaretli / işaretsiz
    c.kutu(20, 30, 150, 44, "int i = -1", MAVI, kod=True)
    c.ok(172, 52, 288, 52, SARI)
    c.yazi(230, 36, "size_t'ye", SOLUK, 11)
    c.yazi(230, 68, "çevrilir", SOLUK, 11)
    c.kutu(290, 30, 250, 44, "18446744073709551615", KIRMIZI, kod=True)
    c.yazi(280, 105, "18446744073709551615 < v.size()  (ör. 3)   →   false", YAZI, 13, kod=True)
    c.yazi(280, 140, "Çözüm: önce i < 0'ı kontrol et ya da indeksi baştan std::size_t tut.", YESIL, 12.5)
    c.kaydet("kart01_6")


# ---------------------------------------------------------------- Kart 02
def kart02():
    c = Cizim(560, 205)  # static üye
    c.yazi(280, 12, "sınıfa ait, tek kopya", SOLUK, 11.5)
    c.kutu(190, 24, 180, 44, "static int canli_ = 3", SARI, "#3a3020", kod=True)
    for i, ad in enumerate("abc"):
        x = 30 + i * 180
        c.kutu(x, 112, 140, 56, f"{ad}\nboyut_  veri_", kod=True, boyut=12.5)
        c.cizgi(x + 70, 112, 280, 68, SARI, kesik=True)
    c.yazi(280, 190, "Her nesnenin kendi boyut_'u var; canli_ hepsinin ortak.", YAZI, 12.5)
    c.kaydet("kart02_5")

    c = Cizim(560, 260)  # satır / sütun dolaşma
    harfler = "abcdefghijkl"
    c.yazi(110, 16, "Görüntü (3 satır × 4 sütun)", SOLUK, 11.5)
    for y in range(3):
        for x in range(4):
            c.kutu(30 + x * 42, 28 + y * 34, 38, 30, harfler[y * 4 + x], kod=True)
    c.yazi(390, 40, "Satır satır (y dışta, x içte):", YESIL, 12.5, kalin=True)
    c.yazi(390, 60, "a b c d e f … → bellekte yan yana", YESIL, 12, kod=True)
    c.yazi(390, 90, "Sütun sütun (x dışta, y içte):", KIRMIZI, 12.5, kalin=True)
    c.yazi(390, 110, "a e i b f j … → her adım 4 ileri", KIRMIZI, 12, kod=True)
    c.yazi(30, 150, "Bellekte (satır-öncelikli):", SOLUK, 11.5, orta=False)
    for i, h in enumerate(harfler):
        c.kutu(30 + i * 42, 165, 38, 30, h, kod=True)
    c.ok(49, 205, 511, 205, YESIL)
    c.ok(49, 165, 217, 165, KIRMIZI, egri=22)
    c.ok(217, 165, 385, 165, KIRMIZI, egri=22)
    c.yazi(280, 235, "1920 genişlikte sütun adımı 1920 bayt atlar → her erişim önbellekte ıskalanır.", YAZI, 12.5)
    c.kaydet("kart02_6")


# ---------------------------------------------------------------- Kart 03
def kart03():
    c = Cizim(560, 225)  # yığın vs öbek
    c.yazi(140, 16, "Yığın (stack)", MAVI, 14, kalin=True)
    c.kutu(30, 30, 220, 140, kesik=True, dolgu="none")
    for i, (ad, ic) in enumerate([("main()", "int a;"), ("f()", "double b;"), ("g()", "int dizi[8];")]):
        c.kutu(50, 130 - i * 40, 180, 34, f"{ad}   {ic}", MAVI if i == 2 else CIZGI, kod=True, boyut=12)
    c.yazi(140, 192, "Hızlı · küçük (~1 MB) · fonksiyon bitince silinir", YAZI, 12)
    c.yazi(420, 16, "Öbek (heap)", YESIL, 14, kalin=True)
    c.kutu(310, 30, 220, 140, kesik=True, dolgu="none")
    c.kutu(325, 45, 110, 34, "vector veri", YESIL, kod=True, boyut=12)
    c.kutu(445, 60, 72, 50, "kare\n(4 MB)", kod=True, boyut=12)
    c.kutu(330, 100, 90, 30, "new int[3]", kod=True, boyut=12)
    c.kutu(360, 135, 130, 26, "make_unique<…>", kod=True, boyut=11.5)
    c.yazi(420, 192, "Büyük · ayırması yavaş · ömrünü RAII yönetir", YAZI, 12)
    c.kaydet("kart03_1")

    c = Cizim(560, 165)  # sarkan referans
    c.yazi(280, 18, "const std::string& f() { std::string s = \"x\"; return s; }", SOLUK, 12, kod=True)
    c.kutu(40, 62, 140, 44, "r (referans)", MAVI, kod=True)
    c.kutu(330, 55, 200, 58, "s\n(f bitti → silindi)", KIRMIZI, "none", SOLUK, kod=True, kesik=True)
    c.carpi(330, 55, 200, 58)
    c.ok(182, 84, 326, 84, KIRMIZI, kesik=True)
    c.yazi(280, 140, "r hâlâ orayı gösteriyor ama kutu artık yok: sarkan (dangling) referans.", YAZI, 12.5)
    c.kaydet("kart03_3")

    c = Cizim(560, 205)  # dolgu (padding)
    def serit(y, parcalar, baslik):
        c.yazi(20, y - 16, baslik, YAZI, 12.5, orta=False, kod=True)
        x = 20
        for ad, renk in parcalar:
            c.kutu(x, y, 40, 32, ad, renk, "#232a3b" if ad == "·" else PANEL, kod=True, kesik=ad == "·")
            x += 43
    a, b, cc, d = ("a", MAVI), ("b", YESIL), ("c", SARI), ("·", CIZGI)
    serit(40, [a, d, d, d, b, b, b, b, cc, d, d, d], "struct { char a; int b; char c; }   → 12 bayt")
    serit(122, [b, b, b, b, a, cc, d, d], "struct { int b; char a; char c; }   → 8 bayt")
    c.yazi(280, 185, "· = dolgu baytı: int 4'ün katı adreste durmak ister.", SOLUK, 12.5)
    c.kaydet("kart03_6")


# ---------------------------------------------------------------- Kart 04
def kart04():
    c = Cizim(560, 205)  # vtable
    c.yazi(95, 22, "EsikDedektoru nesnesi", SOLUK, 11.5)
    c.kutu(30, 36, 130, 40, "vptr", SARI, "#3a3020", kod=True)
    c.kutu(30, 80, 130, 40, "esik_ = 4", kod=True)
    c.yazi(265, 22, "EsikDedektoru vtable", SOLUK, 11.5)
    for i, ad in enumerate(["~Dedektor()", "ad()", "tespit()"]):
        c.kutu(205, 36 + i * 40, 120, 36, ad, MOR, kod=True, boyut=12.5)
        c.ok(327, 54 + i * 40, 361, 54 + i * 40, MOR)
        c.kutu(363, 36 + i * 40, 187, 36, ["~EsikDedektoru()", "EsikDedektoru::ad", "EsikDedektoru::tespit"][i],
               kod=True, boyut=11.5)
    c.ok(162, 56, 201, 54, SARI)
    c.yazi(280, 180, "d->ad():  vptr → tablo → doğru fonksiyon (bir dolaylılık, inline edilemez)", YAZI, 12.5)
    c.kaydet("kart04_1")

    c = Cizim(560, 210)  # shared_ptr
    c.kutu(20, 30, 150, 40, "a (shared_ptr)", MAVI, kod=True, boyut=12.5)
    c.kutu(20, 90, 150, 40, "b (shared_ptr)", MAVI, kod=True, boyut=12.5)
    c.kutu(230, 50, 150, 62, "kontrol bloğu\nsayaç = 2", SARI, kod=True)
    c.kutu(430, 56, 115, 50, "nesne", YESIL, kod=True)
    c.ok(172, 50, 228, 72, MAVI)
    c.ok(172, 110, 228, 92, MAVI)
    c.ok(382, 81, 428, 81, YESIL)
    c.kutu(230, 150, 150, 36, "w (weak_ptr)", SOLUK, kod=True, kesik=True, boyut=12.5)
    c.ok(305, 148, 305, 114, SOLUK, kesik=True)
    c.yazi(470, 168, "weak_ptr sayacı", SOLUK, 11.5)
    c.yazi(470, 184, "artırmaz", SOLUK, 11.5)
    c.kaydet("kart04_3")

    c = Cizim(560, 175)  # dilimleme
    c.yazi(150, 22, "EsikDedektoru esik(4);", SOLUK, 12, kod=True)
    c.kutu(30, 40, 115, 50, "Dedektor\nkısmı", MAVI, kod=True, boyut=12)
    c.kutu(145, 40, 125, 50, "esik_ = 4\n(türemiş kısım)", SARI, kod=True, boyut=12)
    c.ok(275, 65, 340, 65, YAZI)
    c.yazi(420, 22, "Dedektor d = esik;", SOLUK, 12, kod=True)
    c.kutu(345, 40, 115, 50, "Dedektor\nkısmı", MAVI, kod=True, boyut=12)
    c.kutu(462, 40, 85, 50, "kesildi", KIRMIZI, "none", KIRMIZI, kod=True, kesik=True, boyut=12)
    c.yazi(280, 130, "Değerle kopyalayınca türemiş kısım atılır; d artık sadece bir Dedektor.", YAZI, 12.5)
    c.yazi(280, 152, "Çok biçimli nesneyi referans ya da işaretçiyle tut: unique_ptr<Dedektor>", YESIL, 12.5)
    c.kaydet("kart04_5")


# ---------------------------------------------------------------- Kart 05
def kart05():
    c = Cizim(560, 225)  # map vs unordered_map
    c.yazi(140, 16, "std::map (ağaç)", MAVI, 14, kalin=True)
    for (x1, y1), (x2, y2) in [((140, 55), (90, 110)), ((140, 55), (190, 110)), ((90, 110), (60, 165)),
                               ((90, 110), (120, 165))]:
        c.cizgi(x1, y1, x2, y2)
    for x, y, k in [(140, 55, 5), (90, 110, 2), (190, 110, 8), (60, 165, 1), (120, 165, 3)]:
        c.daire(x, y, 17, str(k))
    c.yazi(140, 205, "Sıralı · O(log n)", YAZI, 12.5)
    c.yazi(420, 16, "std::unordered_map (hash)", YESIL, 14, kalin=True)
    zincir = {0: [8, 4], 1: [5], 2: [2], 3: [3, 7, 1]}
    for i in range(4):
        y = 36 + i * 38
        c.kutu(310, y, 34, 30, str(i), YESIL, kod=True)
        for j, k in enumerate(zincir[i]):
            x = 362 + j * 58
            c.ok(x - 16 if j == 0 else x - 10, y + 15, x, y + 15, SOLUK)
            c.kutu(x, y, 46, 30, f"k={k}", kod=True, boyut=12)
    c.yazi(420, 205, "Sırasız · ortalama O(1)", YAZI, 12.5)
    c.kaydet("kart05_1")

    c = Cizim(560, 225)  # iterator geçersizleşmesi
    c.yazi(30, 18, "Önce (kapasite 4, dolu):", SOLUK, 12, orta=False)
    hucreler(c, 30, 32, [1, 2, 3, 4], w=50, h=34)
    c.carpi(30, 32, 218, 34, "#8a4a58")
    c.yazi(270, 40, "push_back(5): yeni, büyük blok ayrılır,", SARI, 12.5, orta=False)
    c.yazi(270, 60, "elemanlar taşınır, eski blok bırakılır.", SARI, 12.5, orta=False)
    c.kutu(65, 96, 40, 24, "it", MAVI, "#24304a", kod=True)
    c.ok(85, 96, 85, 70, MAVI)
    c.yazi(120, 108, "it hâlâ bu ESKİ bloğu gösteriyor → geçersiz!", KIRMIZI, 12.5, orta=False)
    c.yazi(30, 140, "Sonra:", SOLUK, 12, orta=False)
    hucreler(c, 30, 154, [1, 2, 3, 4, 5, None, None, None], w=50, h=34)
    c.yazi(280, 212, "Dolaşırken push_back / erase yapma ya da erase'in döndürdüğü iterator'u kullan.", YAZI, 12)
    c.kaydet("kart05_2")


# ---------------------------------------------------------------- Kart 06
def kart06():
    c = Cizim(560, 200)  # çarpım boyut kuralı
    c.kutu(30, 40, 90, 60, "A\n2 × 3", MAVI, kod=True, boyut=14)
    c.yazi(140, 70, "·", YAZI, 22)
    c.kutu(160, 30, 70, 80, "B\n3 × 4", YESIL, kod=True, boyut=14)
    c.yazi(255, 70, "=", YAZI, 20)
    c.kutu(280, 40, 110, 60, "C\n2 × 4", SARI, kod=True, boyut=14)
    c.cizgi(92, 118, 185, 118, MOR)
    c.yazi(138, 132, "iç boyutlar tutmalı (3 = 3)", MOR, 12)
    c.yazi(335, 125, "sonuç: dış boyutlar", SARI, 12)
    c.yazi(470, 50, "C(i, j) =", SOLUK, 12.5, kod=True)
    c.yazi(470, 72, "A'nın i. satırı", SOLUK, 12)
    c.yazi(470, 90, "· B'nin j. sütunu", SOLUK, 12)
    c.yazi(280, 175, "(4×4)·(2×4) → iç boyutlar 4 ≠ 2: çarpılamaz", KIRMIZI, 13, kod=True)
    c.kaydet("kart06_1")

    c = Cizim(560, 190)  # şablon örnekleme
    c.kutu(170, 15, 220, 44, "template <int R, int C> struct Mat", MOR, kod=True, boyut=12)
    for i, (ad, ic) in enumerate([("Mat<2,2>", "4 double"), ("Mat<4,4>", "16 double"), ("Mat<2,4>", "8 double")]):
        x = 30 + i * 180
        c.kutu(x, 110, 140, 48, f"{ad}\n{ic}", kod=True, boyut=12.5)
        c.ok(280, 60, x + 70, 106, MOR)
    c.yazi(280, 182, "Derleyici her kullanılan boyut için ayrı bir tür üretir (gövdeyi görmesi gerekir).", YAZI, 12)
    c.kaydet("kart06_4")


# ---------------------------------------------------------------- Kart 07
def kart07():
    import math
    c = Cizim(560, 230)  # 1B Kalman: iki çan eğrisinin birleşmesi
    taban, olcek = 190, 130

    def can(mu, sigma, renk, kalin=2):
        pts = []
        for i in range(0, 501):
            x = 20 + i
            u = (x - 20) / 500 * 20 - 0  # 0..20 birim
            yv = math.exp(-0.5 * ((u - mu) / sigma) ** 2) / sigma
            pts.append((x, taban - yv * olcek * 1.0))
        c.egri(pts, renk, kalinlik=kalin)

    c.cizgi(20, taban, 540, taban, CIZGI)
    can(7, 2.0, MAVI)            # tahmin: x=7, P=4
    can(12, 1.5, YESIL)          # ölçüm: z=12, R=2.25
    K = 4 / (4 + 2.25)
    mu = 7 + K * (12 - 7)
    sig = math.sqrt((1 - K) * 4)
    can(mu, sig, SARI, 3)        # sonuç
    c.yazi(140, 120, "tahmin x, P", MAVI, 12.5)
    c.yazi(415, 85, "ölçüm z, R", YESIL, 12.5)
    c.yazi(268, 32, "güncelleme: daha dar!", SARI, 12.5, kalin=True)
    c.yazi(280, 212, "Sonuç ikisinin arasında, ölçüme K oranında yakın; varyansı ikisinden de küçük.", YAZI, 12)
    c.kaydet("kart07_5")

    c = Cizim(560, 180)  # ifade şablonu / auto
    c.kutu(20, 30, 170, 50, "auto e = A + B;", KIRMIZI, kod=True, boyut=13)
    c.ok(192, 55, 258, 55, SOLUK)
    c.kutu(260, 22, 280, 66, "ifade nesnesi:\n\"A ile B'yi sonra toplayacağım\"", SOLUK, kod=True, boyut=12, kesik=True)
    c.kutu(20, 110, 230, 50, "Eigen::Matrix2d m = A + B;", YESIL, kod=True, boyut=12.5)
    c.ok(252, 135, 318, 135, SOLUK)
    c.kutu(320, 112, 220, 46, "hemen hesaplanmış matris", YESIL, kod=True, boyut=12)
    c.kaydet("kart07_3")


# ---------------------------------------------------------------- Kart 08
def kart08():
    c = Cizim(560, 250)  # Kalman döngüsü
    c.kutu(30, 50, 210, 120, "", MAVI)
    c.yazi(135, 70, "TAHMİN", MAVI, 14, kalin=True)
    c.yazi(135, 100, "x = F x", YAZI, 13, kod=True)
    c.yazi(135, 125, "P = F P Fᵀ + Q", YAZI, 13, kod=True)
    c.yazi(135, 152, "belirsizlik büyür", SOLUK, 11.5)
    c.kutu(320, 30, 220, 160, "", YESIL)
    c.yazi(430, 50, "GÜNCELLEME (z geldi)", YESIL, 14, kalin=True)
    for i, t in enumerate(["y = z − H x", "S = H P Hᵀ + R", "K = P Hᵀ S⁻¹", "x = x + K y", "P = (I−KH)P(I−KH)ᵀ+KRKᵀ"]):
        c.yazi(430, 76 + i * 21, t, YAZI, 12.5 if i < 4 else 11, kod=True)
    c.ok(242, 85, 316, 70, SOLUK, egri=0)
    c.ok(318, 160, 244, 150, SOLUK, egri=0)
    c.yazi(280, 205, "ölçüm yoksa (örtülme) yalnız TAHMİN döner: iz \"kör\" ilerler, P büyür", SARI, 12)
    c.yazi(280, 230, "dt kadar zaman → tahmin · kamera karesi → güncelleme", SOLUK, 12)
    c.kaydet("kart08_2")

    c = Cizim(560, 215)  # boyut tablosu görseli
    kutular = [("x", "4×1", 20, 20, 1, 4), ("F", "4×4", 80, 20, 4, 4), ("P", "4×4", 190, 20, 4, 4),
               ("H", "2×4", 300, 20, 4, 2), ("R", "2×2", 410, 20, 2, 2), ("K", "4×2", 480, 20, 2, 4)]
    for ad, b, x, y, w, h in kutular:
        hucre = 18
        for i in range(h):
            for j in range(w):
                c.ham(f'<rect x="{x + j * hucre}" y="{y + 20 + i * hucre}" width="{hucre - 2}" height="{hucre - 2}" '
                      f'rx="2" fill="{PANEL}" stroke="{CIZGI}"/>')
        c.yazi(x + w * hucre / 2, y + 8, ad, SARI, 14, kod=True, kalin=True)
        c.yazi(x + w * hucre / 2, y + 20 + h * hucre + 14, b, SOLUK, 12, kod=True)
    c.yazi(280, 160, "durum: [x, y, vx, vy]   ölçüm: [x, y]", YAZI, 13, kod=True)
    c.yazi(280, 188, "K satır sayısı = durum, sütun sayısı = ölçüm boyutu", SOLUK, 12)
    c.kaydet("kart08_1")

    c = Cizim(560, 220)  # Mahalanobis elipsi
    c.ham(f'<ellipse cx="200" cy="110" rx="150" ry="45" transform="rotate(-20 200 110)" fill="#18273d" stroke="{MAVI}" stroke-width="1.8"/>')
    c.ham(f'<circle cx="200" cy="110" r="80" fill="none" stroke="{SOLUK}" stroke-width="1.2" stroke-dasharray="5 4"/>')
    c.daire(200, 110, 5, "", SARI)
    c.yazi(200, 132, "tahmin", SARI, 11)
    c.ham(f'<circle cx="320" cy="68" r="6" fill="{YESIL}"/>')
    c.yazi(320, 52, "A", YESIL, 13, kod=True, kalin=True)
    c.ham(f'<circle cx="200" cy="40" r="6" fill="{KIRMIZI}"/>')
    c.yazi(218, 34, "B", KIRMIZI, 13, kod=True, kalin=True)
    c.yazi(450, 45, "Öklid: B daha yakın", SOLUK, 12.5)
    c.yazi(450, 70, "Mahalanobis: A içeride,", MAVI, 12.5)
    c.yazi(450, 90, "B kapının dışında", MAVI, 12.5)
    c.yazi(450, 130, "d² = yᵀ S⁻¹ y", YAZI, 13, kod=True)
    c.yazi(450, 152, "2B, %99 → d² < 9,21", SOLUK, 12)
    c.yazi(280, 205, "Elips = S: belirsizlik hareket yönünde uzun, yana dar.", YAZI, 12)
    c.kaydet("kart08_5")


# ---------------------------------------------------------------- Kart 09
def kart09():
    c = Cizim(560, 230)  # iz yaşam döngüsü
    c.kutu(30, 80, 100, 44, "YENİ", SARI, kod=True, kalin=True)
    c.kutu(230, 80, 110, 44, "ONAYLI", YESIL, kod=True, kalin=True)
    c.kutu(430, 80, 100, 44, "KAYIP", MAVI, kod=True, kalin=True)
    c.kutu(30, 175, 100, 36, "silinir", KIRMIZI, kod=True, kesik=True)
    c.kutu(430, 175, 100, 36, "silinir", KIRMIZI, kod=True, kesik=True)
    c.ok(132, 102, 226, 102, YESIL)
    c.yazi(180, 90, "isabet ≥ onay", YESIL, 11.5)
    c.ok(342, 94, 426, 94, MAVI)
    c.yazi(385, 82, "kaçırdı", MAVI, 11.5)
    c.ok(428, 112, 344, 112, YESIL)
    c.yazi(385, 126, "geri geldi", YESIL, 11.5)
    c.ok(80, 126, 80, 171, KIRMIZI)
    c.yazi(140, 150, "kaçırdı", KIRMIZI, 11.5)
    c.ok(480, 126, 480, 171, KIRMIZI)
    c.yazi(410, 150, "kayıp > max", KIRMIZI, 11.5)
    c.ok(10, 102, 26, 102, SOLUK)
    c.yazi(280, 28, "Tek karelik yanlış alarm onay alamaz; örtülen hedef max_kayıp kare bekler.", YAZI, 12)
    c.yazi(280, 50, "Kimlik yalnız silinince kaybolur, asla yeniden kullanılmaz.", SOLUK, 12)
    c.kaydet("kart09_1")

    c = Cizim(560, 210)  # açgözlü vs Macar
    def matris(x0, secili, baslik, renk, alt):
        c.yazi(x0 + 85, 18, baslik, renk, 13.5, kalin=True)
        c.yazi(x0 + 72, 40, "t0", SOLUK, 12, kod=True)
        c.yazi(x0 + 140, 40, "t1", SOLUK, 12, kod=True)
        degerler = [[0.90, 0.80], [0.85, 0.10]]
        for i in range(2):
            c.yazi(x0 + 15, 70 + i * 46, f"iz{i}", SOLUK, 12, kod=True)
            for j in range(2):
                sec = (i, j) in secili
                c.kutu(x0 + 40 + j * 68, 50 + i * 46, 62, 40, f"{degerler[i][j]:.2f}", renk if sec else CIZGI,
                       "#1d2b22" if sec and renk == YESIL else ("#2b2418" if sec else PANEL), kod=True, kalin=sec)
        c.yazi(x0 + 85, 160, alt, YAZI, 12.5)
    matris(20, {(0, 0)}, "Açgözlü", SARI, "0.90 + (iz1 eşleşemedi)")
    matris(300, {(0, 1), (1, 0)}, "Macar (en iyi)", YESIL, "0.80 + 0.85 = 1.65")
    c.yazi(280, 195, "Açgözlü en büyüğü kapar; toplamı en büyük yapan atamayı Macar algoritması bulur.", SOLUK, 12)
    c.kaydet("kart09_4")


# ---------------------------------------------------------------- Kart 10
def kart10():
    c = Cizim(560, 200)  # IDSW zaman çizelgesi
    c.yazi(30, 20, "kare →", SOLUK, 11.5, orta=False)
    for t in range(14):
        x = 40 + t * 36
        c.yazi(x + 15, 38, str(t), SOLUK, 10.5, kod=True)
        if 6 <= t <= 8:
            c.kutu(x, 50, 30, 30, "–", CIZGI, "none", SOLUK, kod=True, kesik=True)
        else:
            iz = 1 if t < 6 else 2
            c.kutu(x, 50, 30, 30, str(iz), YESIL if iz == 1 else SARI, kod=True, kalin=True)
    c.yazi(40, 100, "GT nesnesi 7'nin eşleştiği iz kimliği", YAZI, 12, orta=False)
    c.ok(379, 120, 379, 84, KIRMIZI)
    c.yazi(379, 135, "IDSW = 1 (örtülme sonrası yeni kimlik)", KIRMIZI, 12.5, kalin=True)
    c.yazi(280, 168, "MOTA = 1 − (FN + FP + IDSW) / GT", YAZI, 13, kod=True)
    c.yazi(280, 190, "Örtülme kareleri FN; ama asıl kimlik hatası tek bir IDSW.", SOLUK, 12)
    c.kaydet("kart10_3")

    c = Cizim(560, 220)  # takipçi döngüsü
    adimlar = [("tahmin", MAVI), ("eşleştir", MOR), ("güncelle", YESIL), ("kaçırdı", SARI),
               ("sil", KIRMIZI), ("yeni iz", YESIL), ("çıktı", YAZI)]
    for i, (ad, r) in enumerate(adimlar):
        x = 14 + i * 78
        c.kutu(x, 70, 74, 40, ad, r, kod=True, boyut=11)
        if i < len(adimlar) - 1:
            c.ok(x + 74, 90, x + 78, 90, SOLUK)
    c.yazi(280, 30, "Her karede, tespitler geldiğinde:", YAZI, 12.5)
    c.ok(510, 112, 50, 112, SOLUK, kesik=True, egri=-60)
    c.yazi(280, 190, "sonraki kare", SOLUK, 11.5)
    c.kaydet("kart10_1")


# ---------------------------------------------------------------- Kart 11
def kart11():
    c = Cizim(560, 250)  # önbellek: satır satır vs sütun sütun
    def izgara(x0, baslik, renk, sutun_mu, alt):
        c.yazi(x0 + 110, 18, baslik, renk, 13.5, kalin=True)
        for i in range(4):
            for j in range(4):
                c.kutu(x0 + 20 + j * 50, 34 + i * 34, 44, 28, "", CIZGI)
        c.kutu(x0 + 16, 30, 204, 36, "", SOLUK, "none", kesik=True)
        c.yazi(x0 + 232, 48, "64 B", SOLUK, 10.5, orta=False)
        if sutun_mu:
            for i in range(3):
                c.ok(x0 + 42, 46 + i * 34, x0 + 42, 46 + (i + 1) * 34 - 4, renk)
        else:
            for j in range(3):
                c.ok(x0 + 50 + j * 50, 48, x0 + 50 + (j + 1) * 50 - 12, 48, renk)
        c.yazi(x0 + 110, 186, alt, YAZI, 12)
    izgara(10, "Satır satır (i dış, j iç)", YESIL, False, "bir okuma 16 int getirir")
    izgara(290, "Sütun sütun (j dış, i iç)", KIRMIZI, True, "her adım yeni satır getirir")
    c.yazi(280, 222, "Aynı toplam, aynı sayıda toplama; ölçümde ~2.5–3 kat fark (2048×2048, Debug).", SOLUK, 12)
    c.kaydet("kart11_2")

    c = Cizim(560, 220)  # deadlock çemberi
    c.kutu(40, 40, 130, 44, "thread 1", MAVI, kod=True, kalin=True)
    c.kutu(390, 40, 130, 44, "thread 2", MOR, kod=True, kalin=True)
    c.kutu(40, 140, 130, 44, "a.m_", SARI, kod=True)
    c.kutu(390, 140, 130, 44, "b.m_", SARI, kod=True)
    c.ok(105, 136, 105, 88, YESIL)
    c.yazi(70, 112, "tutuyor", YESIL, 11.5)
    c.ok(455, 136, 455, 88, YESIL)
    c.yazi(490, 112, "tutuyor", YESIL, 11.5)
    c.ok(172, 70, 388, 150, KIRMIZI, kesik=True)
    c.ok(388, 70, 172, 150, KIRMIZI, kesik=True)
    c.yazi(280, 82, "b'yi bekliyor", KIRMIZI, 11.5)
    c.yazi(280, 140, "a'yı bekliyor", KIRMIZI, 11.5)
    c.yazi(280, 205, "Çözüm: std::scoped_lock kilit(a.m_, b.m_);  ya da hep aynı sırada kilitle", YAZI, 12, kod=True)
    c.kaydet("kart11_5")


# ---------------------------------------------------------------- Kart 12
def kart12():
    c = Cizim(560, 220)  # üretici-tüketici
    c.kutu(20, 80, 110, 50, "üretici\nkoy()", MAVI, kod=True)
    c.kutu(430, 80, 110, 50, "tüketici\nal()", YESIL, kod=True)
    hucreler(c, 175, 87, [7, 8, 9, None, None], w=40, h=36, bosluk=4)
    c.ok(132, 105, 172, 105, MAVI)
    c.ok(392, 105, 428, 105, YESIL)
    c.yazi(280, 70, "mutex + queue", SOLUK, 11.5)
    c.ok(90, 135, 470, 135, SARI, kesik=True, egri=-45)
    c.yazi(280, 172, "notify_one(): \"eleman koydum\"", SARI, 12, kod=True)
    c.yazi(280, 22, "cv_.wait(kilit, [&]{ return !q_.empty() || kapali_; });", YAZI, 12, kod=True)
    c.yazi(280, 42, "koşul yanlışsa uyu (kilidi bırak); uyanınca koşulu yeniden kontrol et", SOLUK, 11.5)
    c.yazi(280, 205, "kapat(): kapali_ = true; notify_all() → bütün tüketiciler uyanır, al() false döner", SOLUK, 11.5)
    c.kaydet("kart12_1")

    c = Cizim(560, 205)  # halka tampon
    degerler = ["C", None, "A", "B"]
    for i, d in enumerate(degerler):
        renk = YESIL if d else CIZGI
        c.kutu(100 + i * 90, 66, 80, 46, d or "", renk, kod=True, kalin=bool(d), kesik=d is None)
        c.yazi(140 + i * 90, 54, f"[{i}]", SOLUK, 11, kod=True)
    c.ok(320, 150, 320, 116, MAVI)
    c.yazi(320, 162, "bas_ = 2 (en eski)", MAVI, 12, kod=True)
    c.ok(230, 176, 230, 116, SARI)
    c.yazi(230, 188, "yaz: (bas_ + adet_) % 4 = 1", SARI, 12, kod=True)
    c.ok(462, 89, 498, 89, SOLUK)
    c.ok(98, 89, 62, 89, SOLUK)
    c.yazi(40, 89, "↻", SOLUK, 18)
    c.yazi(280, 25, "kapasite 4, adet_ 3 · okuma sırası A, B, C · dolunca: reddet ya da en eskinin üstüne yaz", YAZI, 12)
    c.kaydet("kart12_4")


# ---------------------------------------------------------------- Kart 13
def kart13():
    c = Cizim(560, 190)  # endianness
    c.yazi(280, 20, "uint32_t 0x12345678 bellekte (adres →)", YAZI, 13)
    c.yazi(70, 66, "Little", YESIL, 13, kalin=True)
    hucreler(c, 130, 48, ["78", "56", "34", "12"], w=56, renk=YESIL)
    c.yazi(390, 66, "x86, ARM, MAVLink", SOLUK, 11.5, orta=False)
    c.yazi(70, 116, "Big", MAVI, 13, kalin=True)
    hucreler(c, 130, 98, ["12", "34", "56", "78"], w=56, renk=MAVI)
    c.yazi(390, 116, "ağ sırası (TCP/IP)", SOLUK, 11.5, orta=False)
    c.yazi(280, 165, "deger = p[0] | p[1]<<8 | p[2]<<16 | uint32_t(p[3])<<24;   // LE, makineden bağımsız", YAZI, 11.5, kod=True)
    c.kaydet("kart13_1")

    c = Cizim(560, 180)  # dolgu
    c.yazi(280, 20, "struct { uint8_t tip; uint32_t zaman; };   sizeof = 8", YAZI, 13, kod=True)
    for i in range(8):
        if i == 0:
            renk, d, m = SARI, PANEL, "tip"
        elif i < 4:
            renk, d, m = SOLUK, "none", "?"
        else:
            renk, d, m = MAVI, PANEL, "z"
        c.kutu(60 + i * 56, 50, 50, 40, m, renk, d, kod=True, kesik=0 < i < 4)
        c.yazi(85 + i * 56, 102, str(i), SOLUK, 10.5, kod=True)
    c.yazi(280, 122, "3 bayt dolgu: uint32_t 4'ün katı adreste başlasın", SOLUK, 12)
    c.yazi(280, 155, "Paket 5 bayt, struct 8 bayt → memcpy alanları kaydırır. Alan alan oku.", KIRMIZI, 12.5)
    c.kaydet("kart13_3")


# ---------------------------------------------------------------- Kart 14
def kart14():
    c = Cizim(560, 170)  # arka plan farkı hattı
    adimlar = [("kare", MAVI), ("|kare−arka|", MOR), ("eşik", SARI), ("açma", SARI), ("kontur", YESIL), ("kutular", YESIL)]
    for i, (ad, r) in enumerate(adimlar):
        x = 8 + i * 92
        c.kutu(x, 50, 84, 40, ad, r, kod=True, boyut=11.5)
        if i < len(adimlar) - 1:
            c.ok(x + 85, 70, x + 91, 70, SOLUK)
    c.kutu(100, 118, 84, 34, "arka", MAVI, kod=True, boyut=11.5, kesik=True)
    c.ok(142, 116, 142, 93, MAVI)
    c.ok(186, 135, 300, 135, SOLUK, kesik=True)
    c.yazi(400, 135, "arka = (1−α)·arka + α·kare", SOLUK, 11.5, kod=True)
    c.yazi(280, 22, "Sabit kamera, derin öğrenme yok: fark → eşik → gürültü temizliği → kutu", YAZI, 12.5)
    c.kaydet("kart14_1")

    c = Cizim(560, 200)  # morfolojik açma
    ham = ["...........", "..#.....#..", ".....####..", "....#####..", "....#####..", ".....####..", "#.........."]
    acik = ["...........", "...........", ".....####..", "....#####..", "....#####..", ".....####..", "..........."]
    def izgara(x0, satirlar, baslik):
        c.yazi(x0 + 66, 20, baslik, YAZI, 12.5, kalin=True)
        for i, sat in enumerate(satirlar):
            for j, ch in enumerate(sat):
                dolu = ch == "#"
                c.ham(f'<rect x="{x0 + j * 12}" y="{36 + i * 12}" width="11" height="11" '
                      f'fill="{YESIL if dolu else PANEL}" stroke="{CIZGI}" stroke-width="0.5"/>')
    izgara(40, ham, "eşikten sonra")
    izgara(380, acik, "açmadan sonra")
    c.ok(190, 78, 370, 78, SOLUK)
    c.yazi(280, 66, "erozyon → genleşme", SOLUK, 11.5)
    c.yazi(280, 160, "Tek piksellik gürültü silindi, büyük nesne yerinde kaldı.", YAZI, 12)
    c.yazi(280, 182, "Kapama (genleşme → erozyon) tersini yapar: nesnedeki küçük delikleri doldurur.", SOLUK, 11.5)
    c.kaydet("kart14_2")


# ---------------------------------------------------------------- Kart 15
def kart15():
    c = Cizim(560, 210)  # use-after-free
    c.yazi(280, 18, "const Kutu& eb = v[1];   v.push_back(yeni);   eb.w  ← ?", YAZI, 12.5, kod=True)
    c.yazi(60, 60, "eski blok", SOLUK, 12)
    hucreler(c, 110, 44, ["k0", "k1", "k2"], w=50, renk=KIRMIZI)
    c.carpi(108, 42, 152, 40)
    c.yazi(330, 60, "delete edildi", KIRMIZI, 12, orta=False)
    c.yazi(60, 130, "yeni blok", SOLUK, 12)
    hucreler(c, 110, 114, ["k0", "k1", "k2", "yeni", None, None], w=50, renk=YESIL)
    c.ok(185, 176, 185, 84, KIRMIZI, kesik=True)
    c.yazi(300, 190, "eb hâlâ eski bloğu gösteriyor → heap-use-after-free", KIRMIZI, 12)
    c.kaydet("kart15_2")


if __name__ == "__main__":
    CIKTI.mkdir(exist_ok=True)
    for f in (kart01, kart02, kart03, kart04, kart05, kart06, kart07, kart08, kart09, kart10, kart11, kart12, kart13, kart14, kart15):
        f()
    print("çizimler:", sorted(p.name for p in CIKTI.glob("*.svg")))
