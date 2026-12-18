#include <cmath>
#include <stdexcept>

#include "cozum.hpp"
#include "kontrol.hpp"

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

// İki matris aynı boyutta ve her elemanı yakın mı?
bool esit(const Matris& a, const Matris& b, double tol = 1e-12) {
    if (a.satir() != b.satir() || a.sutun() != b.sutun()) return false;
    for (int i = 0; i < a.satir(); ++i)
        for (int j = 0; j < a.sutun(); ++j)
            if (std::fabs(a(i, j) - b(i, j)) > tol) return false;
    return true;
}

int main() {
    kontrol::baslik("operator(): okuma ve yazma");
    Matris m(2, 3, {1, 2, 3,
                    4, 5, 6});
    KONTROL_YAKIN(1.0, m(0, 0), 1e-12);
    KONTROL_YAKIN(6.0, m(1, 2), 1e-12);
    KONTROL_YAKIN(4.0, m(1, 0), 1e-12);
    m(1, 0) = 9.0;
    KONTROL_YAKIN(9.0, m(1, 0), 1e-12);
    const Matris& salt_okunur = m;
    KONTROL_YAKIN(2.0, salt_okunur(0, 1), 1e-12);
    KONTROL(firlatir_mi<std::out_of_range>([&] { m(2, 0) = 1.0; }));
    KONTROL(firlatir_mi<std::out_of_range>([&] { (void)salt_okunur(0, -1); }));

    kontrol::baslik("birim ve transpoz");
    KONTROL(esit(Matris::birim(3), Matris(3, 3, {1, 0, 0, 0, 1, 0, 0, 0, 1})));
    const Matris a(2, 3, {1, 2, 3, 4, 5, 6});
    const Matris at = a.transpoz();
    KONTROL_ESIT(3, at.satir());
    KONTROL_ESIT(2, at.sutun());
    KONTROL(esit(at, Matris(3, 2, {1, 4, 2, 5, 3, 6})));

    kontrol::baslik("toplama");
    KONTROL(esit(a + a, Matris(2, 3, {2, 4, 6, 8, 10, 12})));
    KONTROL(firlatir_mi<std::invalid_argument>([&] { (void)(a + at); }));

    kontrol::baslik("çarpma: (2×3)·(3×2) = (2×2)");
    const Matris b(3, 2, {7, 8, 9, 10, 11, 12});
    const Matris ab = a * b;
    KONTROL_ESIT(2, ab.satir());
    KONTROL_ESIT(2, ab.sutun());
    KONTROL(esit(ab, Matris(2, 2, {58, 64, 139, 154})));
    KONTROL(esit(a * Matris::birim(3), a));          // A·I = A
    KONTROL(esit(Matris::birim(2) * a, a));          // I·A = A
    KONTROL(firlatir_mi<std::invalid_argument>([&] { (void)(a * a); }));  // (2×3)·(2×3) olmaz

    kontrol::baslik("sayıyla çarpma ve bir özdeşlik");
    KONTROL(esit(2.0 * a, a + a));
    KONTROL(esit((a * b).transpoz(), b.transpoz() * a.transpoz()));  // (AB)ᵀ = BᵀAᵀ

    kontrol::baslik("Kalman'dan bir satır: F·P·Fᵀ");
    // F: konum += hız (dt = 1), P: konum varyansı 1, hız varyansı 4, ilişkisiz
    const Matris F(2, 2, {1, 1, 0, 1});
    const Matris P(2, 2, {1, 0, 0, 4});
    KONTROL(esit(F * P * F.transpoz(), Matris(2, 2, {5, 4, 4, 4})));

    return kontrol::sonuc();
}
