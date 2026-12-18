#include <cmath>
#include <cstdint>

#include "cozum.hpp"
#include "kontrol.hpp"

// Tekrarlanabilir "rastgele" gürültü: her çalıştırmada aynı sayılar. Ortalama 0, -2..+2 arası.
std::vector<double> gurultu(int n) {
    std::vector<double> g;
    std::uint32_t s = 12345;
    for (int i = 0; i < n; ++i) {
        s = s * 1664525u + 1013904223u;
        g.push_back((static_cast<double>(s >> 8) / 16777216.0) * 4.0 - 2.0);
    }
    return g;
}

int main() {
    kontrol::baslik("tek adım, elle hesaplanmış");
    Kalman1B kf{0.0, 1.0, 0.0, 1.0};  // x=0, P=1, Q=0, R=1
    kf.tahmin();
    KONTROL_YAKIN(1.0, kf.P, 1e-12);           // Q = 0: P değişmez
    const double K1 = kf.guncelle(2.0);
    KONTROL_YAKIN(0.5, K1, 1e-12);             // P = R → yarı yarıya güven
    KONTROL_YAKIN(1.0, kf.x, 1e-12);
    KONTROL_YAKIN(0.5, kf.P, 1e-12);
    const double K2 = kf.guncelle(2.0);
    KONTROL_YAKIN(1.0 / 3.0, K2, 1e-12);       // P küçüldü → ölçüme daha az güven
    KONTROL_YAKIN(4.0 / 3.0, kf.x, 1e-12);

    kontrol::baslik("tahmin adımı belirsizliği büyütür");
    Kalman1B b{5.0, 2.0, 0.5, 1.0};
    b.tahmin();
    KONTROL_YAKIN(5.0, b.x, 1e-12);
    KONTROL_YAKIN(2.5, b.P, 1e-12);

    kontrol::baslik("K'nın uç durumları");
    Kalman1B mukemmel_sensor{0.0, 4.0, 0.0, 0.0};
    KONTROL_YAKIN(1.0, mukemmel_sensor.guncelle(7.0), 1e-12);   // R = 0 → K = 1
    KONTROL_YAKIN(7.0, mukemmel_sensor.x, 1e-12);
    Kalman1B kotu_sensor{0.0, 1.0, 0.0, 1e6};
    KONTROL(kotu_sensor.guncelle(7.0) < 1e-5);                    // R çok büyük → K ≈ 0
    KONTROL(std::fabs(kotu_sensor.x) < 1e-4);

    kontrol::baslik("Q = 0 ve büyük başlangıç P'si: ortalama alır");
    const std::vector<double> z = {1, 2, 3, 4, 5, 6};
    const std::vector<double> xs = filtrele({0.0, 1e9, 0.0, 4.0}, z);
    KONTROL_ESIT(z.size(), xs.size());
    if (xs.size() == z.size()) {
        KONTROL_YAKIN(1.0, xs[0], 1e-6);   // ilk ölçüme tamamen inanır
        KONTROL_YAKIN(3.5, xs[5], 1e-6);   // altı ölçümün ortalaması
    }

    kontrol::baslik("kararlı durum: Q = R = 1 → P = 0,618");
    Kalman1B kd{0.0, 10.0, 1.0, 1.0};
    for (int i = 0; i < 50; ++i) {
        kd.tahmin();
        kd.guncelle(0.0);
    }
    KONTROL_YAKIN((std::sqrt(5.0) - 1.0) / 2.0, kd.P, 1e-9);

    kontrol::baslik("gürültüyü gerçekten azaltıyor mu?");
    const double gercek = 10.0;
    const std::vector<double> g = gurultu(200);
    std::vector<double> olcum;
    for (double e : g) olcum.push_back(gercek + e);
    const std::vector<double> f = filtrele({olcum[0], 1.0, 0.001, 1.33}, olcum);
    double ham_hata = 0, filtre_hata = 0;
    if (f.size() == olcum.size()) {
        for (std::size_t i = 100; i < olcum.size(); ++i) {   // ilk 100 adım ısınma
            ham_hata += std::fabs(olcum[i] - gercek);
            filtre_hata += std::fabs(f[i] - gercek);
        }
    }
    KONTROL(f.size() == olcum.size() && filtre_hata < ham_hata / 4.0);

    return kontrol::sonuc();
}
