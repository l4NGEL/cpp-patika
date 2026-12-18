#include <cmath>

#include "cozum.hpp"
#include "kontrol.hpp"

using Ciftler = std::vector<std::pair<int, int>>;
using Liste = std::vector<int>;

int main() {
    kontrol::baslik("IoU matrisi");
    const std::vector<Kutu> izler = {{0, 0, 10, 10}, {50, 50, 10, 10}};
    const std::vector<Kutu> tespitler = {{51, 50, 10, 10}, {200, 200, 10, 10}, {0, 0, 10, 10}};
    const Matris M = iou_matrisi(izler, tespitler);
    KONTROL_ESIT(std::size_t{2}, M.size());
    if (M.size() == 2 && M[0].size() == 3 && M[1].size() == 3) {
        KONTROL_YAKIN(1.0, M[0][2], 1e-12);
        KONTROL_YAKIN(90.0 / 110.0, M[1][0], 1e-12);
        KONTROL_YAKIN(0.0, M[0][1], 1e-12);
    } else {
        kontrol::raporla(false, "iou_matrisi 2×3 olmalı", __FILE__, __LINE__);
    }

    kontrol::baslik("kutulardan eşleştirme");
    const Eslestirme e = eslestir(izler, tespitler, 0.3);
    KONTROL(e.ciftler == Ciftler({{0, 2}, {1, 0}}));
    KONTROL(e.esiz_izler.empty());
    KONTROL(e.esiz_tespitler == Liste({1}));

    kontrol::baslik("global açgözlü, satır satır değil");
    // iz0 t1'i (0.6) t0'dan (0.5) çok ister ama iz1 t1'e 0.9 ile çok daha iyi uyuyor.
    const Matris G = {{0.5, 0.6},
                      {0.0, 0.9}};
    const Eslestirme g = acgozlu(G, 2, 2, 0.3);
    KONTROL(g.ciftler == Ciftler({{0, 0}, {1, 1}}));
    KONTROL(g.esiz_izler.empty() && g.esiz_tespitler.empty());

    kontrol::baslik("açgözlü en iyi değildir (Macar farklı bulur)");
    const Matris H = {{0.90, 0.80},
                      {0.85, 0.10}};
    const Eslestirme h = acgozlu(H, 2, 2, 0.3);
    KONTROL(h.ciftler == Ciftler({{0, 0}}));      // açgözlü: 0.90'ı kaptı
    KONTROL(h.esiz_izler == Liste({1}));          // iz1'e yalnız 0.10 kaldı: eşik altı
    KONTROL(h.esiz_tespitler == Liste({1}));

    kontrol::baslik("eşik sınırı");
    const Matris S = {{0.3, 0.29}};
    const Eslestirme s = acgozlu(S, 1, 2, 0.3);
    KONTROL(s.ciftler == Ciftler({{0, 0}}));      // eşiğe eşit: eşleşir
    KONTROL(s.esiz_tespitler == Liste({1}));

    kontrol::baslik("boş girdiler");
    const Eslestirme bos1 = eslestir({}, tespitler, 0.3);
    KONTROL(bos1.ciftler.empty() && bos1.esiz_izler.empty() && bos1.esiz_tespitler == Liste({0, 1, 2}));
    const Eslestirme bos2 = eslestir(izler, {}, 0.3);
    KONTROL(bos2.ciftler.empty() && bos2.esiz_izler == Liste({0, 1}) && bos2.esiz_tespitler.empty());

    kontrol::baslik("çok hedef");
    std::vector<Kutu> iz, te;
    for (int i = 0; i < 20; ++i) {
        iz.push_back({i * 30.0, 0, 20, 20});
        te.push_back({(19 - i) * 30.0 + 2, 1, 20, 20});   // ters sırada, biraz kaymış
    }
    const Eslestirme c = eslestir(iz, te, 0.3);
    bool dogru = c.ciftler.size() == 20;
    for (std::size_t k = 0; dogru && k < c.ciftler.size(); ++k)
        dogru = c.ciftler[k].first == static_cast<int>(k) && c.ciftler[k].second == 19 - static_cast<int>(k);
    KONTROL(dogru);

    return kontrol::sonuc();
}
