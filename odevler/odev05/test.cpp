#include "cozum.hpp"
#include "kontrol.hpp"

// Görüntünün dışındaysa -1 döndürür (boyut yanlışsa test çökmesin diye).
int px(const Goruntu& g, int x, int y) { return g.icinde_mi(x, y) ? g.at(x, y) : -1; }

bool ayni_boy(const Goruntu& a, const Goruntu& b) {
    return a.genislik() == b.genislik() && a.yukseklik() == b.yukseklik();
}

int main() {
    kontrol::baslik("ortalama_filtre3: düz görüntü düz kalır (kenarlar dahil)");
    const Goruntu duz(4, 3, 50);
    const Goruntu duz_f = ortalama_filtre3(duz);
    KONTROL(ayni_boy(duz, duz_f));
    KONTROL_ESIT(50, px(duz_f, 1, 1));
    KONTROL_ESIT(50, px(duz_f, 0, 0));  // köşe: 9'a bölersen 22 çıkar
    KONTROL_ESIT(50, px(duz_f, 3, 1));  // kenar

    kontrol::baslik("ortalama_filtre3: tek parlak nokta yayılır");
    Goruntu nokta(5, 5, 0);
    nokta.at(2, 2) = 90;
    const Goruntu nf = ortalama_filtre3(nokta);
    KONTROL_ESIT(10, px(nf, 2, 2));  // yerinde (in-place) yazarsan burası bozulur
    KONTROL_ESIT(10, px(nf, 1, 1));
    KONTROL_ESIT(10, px(nf, 3, 2));
    KONTROL_ESIT(0, px(nf, 0, 0));
    KONTROL_ESIT(0, px(nf, 2, 0));
    KONTROL_ESIT(90, px(nokta, 2, 2));  // girdi değişmemeli

    kontrol::baslik("ortalama_filtre3: yuvarlama");
    Goruntu ikili(2, 1, 0);
    ikili.at(1, 0) = 1;  // her pikselin penceresi {0, 1}: 0.5 -> 1
    const Goruntu iff = ortalama_filtre3(ikili);
    KONTROL_ESIT(1, px(iff, 0, 0));
    KONTROL_ESIT(1, px(iff, 1, 0));
    Goruntu uclu(3, 1, 0);
    uclu.at(2, 0) = 1;  // ortadaki: 1/3 -> 0, sağdaki: 1/2 -> 1
    const Goruntu uf = ortalama_filtre3(uclu);
    KONTROL_ESIT(0, px(uf, 1, 0));
    KONTROL_ESIT(1, px(uf, 2, 0));

    kontrol::baslik("esikle ve beyaz_say");
    Goruntu t(3, 1, 0);
    t.at(0, 0) = 100;
    t.at(1, 0) = 101;
    t.at(2, 0) = 250;
    const Goruntu m = esikle(t, 100);
    KONTROL(ayni_boy(t, m));
    KONTROL_ESIT(0, px(m, 0, 0));  // eşit: kesin büyük değil
    KONTROL_ESIT(255, px(m, 1, 0));
    KONTROL_ESIT(255, px(m, 2, 0));
    KONTROL_ESIT(2, beyaz_say(m));
    KONTROL_ESIT(0, beyaz_say(Goruntu(4, 4, 0)));

    kontrol::baslik("hepsi bir arada: gürültülü sıcak nokta");
    // Termal kamera benzetimi: 7x7 soğuk zemin, ortada 3x3 sıcak hedef, bir de tek pikselli gürültü.
    Goruntu sahne(7, 7, 20);
    for (int y = 2; y <= 4; ++y)
        for (int x = 2; x <= 4; ++x) sahne.at(x, y) = 200;
    sahne.at(6, 0) = 255;  // tek piksellik gürültü
    const Goruntu maske = esikle(ortalama_filtre3(sahne), 90);
    KONTROL_ESIT(255, px(maske, 3, 3));  // hedef kaldı
    KONTROL_ESIT(0, px(maske, 6, 0));    // gürültü filtreyle söndü
    KONTROL_ESIT(9, beyaz_say(maske));

    return kontrol::sonuc();
}
