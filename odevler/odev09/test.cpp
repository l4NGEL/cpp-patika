#include "cozum.hpp"
#include "kontrol.hpp"

// Testlerde tespitleri x alanıyla tanıyoruz (x = kimlik numarası gibi).
std::vector<int> kimlikler(const std::vector<Tespit>& t) {
    std::vector<int> k;
    for (const auto& d : t) k.push_back(static_cast<int>(d.x));
    return k;
}

Tespit T(int kimlik, double guven, int sinif) { return {double(kimlik), 0, 10, 10, guven, sinif}; }

int main() {
    const std::vector<Tespit> orijinal = {T(0, 0.30, 0), T(1, 0.90, 1), T(2, 0.50, 0),
                                          T(3, 0.90, 0), T(4, 0.10, 1), T(5, 0.50, 1)};

    kontrol::baslik("guvene_gore_sirala");
    auto s = orijinal;
    guvene_gore_sirala(s);
    // 0.90 ikilisi (1, 3) ve 0.50 ikilisi (2, 5) kendi içinde orijinal sırada kalmalı
    KONTROL(kimlikler(s) == std::vector<int>({1, 3, 2, 5, 0, 4}));

    kontrol::baslik("dusuk_guveni_ele");
    auto e = orijinal;
    dusuk_guveni_ele(e, 0.50);
    KONTROL(kimlikler(e) == std::vector<int>({1, 2, 3, 5}));  // 0.50 eşit: kalır
    auto bos = std::vector<Tespit>{};
    dusuk_guveni_ele(bos, 0.5);
    KONTROL(bos.empty());

    kontrol::baslik("sinif_say");
    KONTROL_ESIT(3, sinif_say(orijinal, 0));
    KONTROL_ESIT(3, sinif_say(orijinal, 1));
    KONTROL_ESIT(0, sinif_say(orijinal, 7));

    kontrol::baslik("en_iyi_n");
    const auto ilk3 = en_iyi_n(orijinal, 3);
    KONTROL_ESIT(std::size_t{3}, ilk3.size());
    if (ilk3.size() == 3) {
        KONTROL_YAKIN(0.90, ilk3[0].guven, 1e-12);
        KONTROL_YAKIN(0.90, ilk3[1].guven, 1e-12);
        KONTROL_YAKIN(0.50, ilk3[2].guven, 1e-12);
    }
    KONTROL_ESIT(std::size_t{6}, en_iyi_n(orijinal, 100).size());
    KONTROL_ESIT(std::size_t{0}, en_iyi_n(orijinal, 0).size());

    kontrol::baslik("ortalama_guven");
    KONTROL_YAKIN(0.533333333333, ortalama_guven(orijinal), 1e-9);
    KONTROL_YAKIN(0.0, ortalama_guven({}), 1e-12);

    return kontrol::sonuc();
}
