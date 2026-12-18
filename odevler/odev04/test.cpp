#include <stdexcept>

#include "cozum.hpp"
#include "kontrol.hpp"

// f() çağrısı Hata türünde bir istisna fırlatıyor mu?
template <typename Hata, typename F>
bool firlatir_mi(F f) {
    try {
        f();
    } catch (const Hata&) {
        return true;
    } catch (...) {
        return false;
    }
    return false;
}

// Ham bellekteki i. bayt; dizi o kadar uzun değilse -1 (test çökmesin diye).
int bellek(const Goruntu& g, std::size_t i) {
    return i < g.veri().size() ? g.veri()[i] : -1;
}

int main() {
    kontrol::baslik("kurucu");
    const Goruntu g(3, 2, 7);
    KONTROL_ESIT(3, g.genislik());
    KONTROL_ESIT(2, g.yukseklik());
    KONTROL_ESIT(std::size_t{6}, g.veri().size());
    KONTROL_ESIT(7, bellek(g, 5));
    KONTROL(firlatir_mi<std::invalid_argument>([] { Goruntu bozuk(0, 5); }));
    KONTROL(firlatir_mi<std::invalid_argument>([] { Goruntu bozuk(-3, 4); }));

    kontrol::baslik("icinde_mi");
    KONTROL(g.icinde_mi(0, 0));
    KONTROL(g.icinde_mi(2, 1));
    KONTROL(!g.icinde_mi(3, 0));  // genişlik 3: son x = 2
    KONTROL(!g.icinde_mi(0, 2));
    KONTROL(!g.icinde_mi(-1, 0));

    kontrol::baslik("at ve satır-öncelikli düzen");
    Goruntu h(3, 2);
    h.at(2, 1) = 255;  // (x=2, y=1) -> 1*3 + 2 = 5
    h.at(1, 0) = 9;    // (x=1, y=0) -> 1
    KONTROL_ESIT(255, bellek(h, 5));
    KONTROL_ESIT(9, bellek(h, 1));
    KONTROL_ESIT(0, bellek(h, 3));  // (0, 1): x ile y'yi karıştırdıysan burası bozulur
    KONTROL_ESIT(255, h.at(2, 1));
    const Goruntu& salt_okunur = h;
    KONTROL_ESIT(9, salt_okunur.at(1, 0));  // const sürüm
    KONTROL(firlatir_mi<std::out_of_range>([&] { h.at(3, 0) = 1; }));
    KONTROL(firlatir_mi<std::out_of_range>([&] { (void)salt_okunur.at(0, -1); }));

    kontrol::baslik("doldur");
    h.doldur(42);
    bool hepsi_42 = !h.veri().empty();
    for (auto px : h.veri()) hepsi_42 = hepsi_42 && px == 42;
    KONTROL(hepsi_42);

    return kontrol::sonuc();
}
