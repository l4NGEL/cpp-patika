#include <iostream>
#include <numeric>
#include <stdexcept>
#include <thread>

#include "cozum.hpp"
#include "kontrol.hpp"

using namespace std::chrono_literals;

int main() {
    kontrol::baslik("Zamanlayıcı");
    Zamanlayici z;
    std::this_thread::sleep_for(30ms);
    const double a = z.gecen_ms();
    KONTROL(a >= 25.0 && a < 1000.0);  // uyku en az 30 ms; Windows biraz fazla uyutabilir
    const double b = z.gecen_ms();
    KONTROL(b >= a);                   // steady_clock geri gitmez
    z.sifirla();
    KONTROL(z.gecen_ms() < 25.0);

    kontrol::baslik("olc_ms");
    int sayac = 0;
    const double t = olc_ms([&] { ++sayac; std::this_thread::sleep_for(20ms); }, 3);
    KONTROL_ESIT(3, sayac);            // f tam 3 kez çalıştı
    KONTROL(t >= 15.0 && t < 1000.0);
    bool firladi = false;
    try { (void)olc_ms([] {}, 0); } catch (const std::invalid_argument&) { firladi = true; }
    KONTROL(firladi);

    kontrol::baslik("iki dolaşma aynı toplamı verir");
    std::vector<int> kucuk(3 * 4);
    std::iota(kucuk.begin(), kucuk.end(), 1);  // 1..12
    KONTROL_ESIT(78LL, satir_satir_topla(kucuk, 3, 4));
    KONTROL_ESIT(78LL, sutun_sutun_topla(kucuk, 3, 4));
    std::vector<int> buyuk_deger(2, 2'000'000'000);
    KONTROL_ESIT(4'000'000'000LL, satir_satir_topla(buyuk_deger, 1, 2));  // int taşmasın!

    kontrol::baslik("önbellek: sütun sütun dolaşmak yavaş");
    const int N = 2048;
    std::vector<int> m(static_cast<std::size_t>(N) * N, 1);
    long long s1 = 0, s2 = 0;
    const double t_satir = olc_ms([&] { s1 = satir_satir_topla(m, N, N); }, 3);
    const double t_sutun = olc_ms([&] { s2 = sutun_sutun_topla(m, N, N); }, 3);
    KONTROL_ESIT(static_cast<long long>(N) * N, s1);
    KONTROL_ESIT(s1, s2);
    std::cout << "    satır satır: " << t_satir << " ms,  sütun sütun: " << t_sutun << " ms  (oran "
              << (t_satir > 0 ? t_sutun / t_satir : 0) << ")\n";
    KONTROL(t_satir > 0 && t_sutun > 1.3 * t_satir);

    return kontrol::sonuc();
}
