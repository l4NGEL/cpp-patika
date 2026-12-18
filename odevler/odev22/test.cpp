#include <numeric>
#include <stdexcept>
#include <thread>

#include "bekci.hpp"
#include "cozum.hpp"
#include "kontrol.hpp"

int main() {
    kontrol::Bekci bekci(20);

    kontrol::baslik("paralel toplama");
    std::vector<int> v(1'000'003);
    std::iota(v.begin(), v.end(), 0);  // 0 .. 1'000'002
    const long long beklenen = 1'000'002LL * 1'000'003LL / 2;
    for (int n : {1, 2, 3, 4, 7, 16}) KONTROL_ESIT(beklenen, paralel_topla(v, n));
    KONTROL_ESIT(6LL, paralel_topla({1, 2, 3}, 8));  // thread sayısı eleman sayısından fazla
    KONTROL_ESIT(0LL, paralel_topla({}, 4));
    bool firladi = false;
    try { (void)paralel_topla(v, 0); } catch (const std::invalid_argument&) { firladi = true; }
    KONTROL(firladi);

    kontrol::baslik("veri yarışı: 8 thread aynı sayacı artırıyor");
    Sayac s;
    {
        std::vector<std::thread> th;
        for (int t = 0; t < 8; ++t)
            th.emplace_back([&s] { for (int i = 0; i < 100'000; ++i) s.artir(); });
        for (auto& x : th) x.join();
    }
    KONTROL_ESIT(800'000LL, s.deger());  // kilit yoksa genelde daha az çıkar

    kontrol::baslik("transfer");
    Hesap a(1000), b(500);
    transfer(a, b, 300);
    KONTROL_ESIT(700LL, a.bakiye());
    KONTROL_ESIT(800LL, b.bakiye());

    kontrol::baslik("ters yönde eşzamanlı transfer: kilitlenmemeli, para kaybolmamalı");
    {
        std::thread t1([&] { for (int i = 0; i < 50'000; ++i) transfer(a, b, 1); });
        std::thread t2([&] { for (int i = 0; i < 50'000; ++i) transfer(b, a, 1); });
        t1.join();
        t2.join();
    }
    KONTROL_ESIT(1500LL, a.bakiye() + b.bakiye());
    KONTROL_ESIT(700LL, a.bakiye());  // ikisi aynı miktarı taşıdı

    return kontrol::sonuc();
}
