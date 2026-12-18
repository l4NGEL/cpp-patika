#include <stdexcept>
#include <thread>
#include <vector>

#include "bekci.hpp"
#include "cozum.hpp"
#include "kontrol.hpp"

int main() {
    kontrol::Bekci bekci(20);

    kontrol::baslik("temel");
    HalkaTampon h(3);
    int x = -1;
    KONTROL_ESIT(std::size_t{3}, h.kapasite());
    KONTROL(h.bos() && !h.dolu());
    KONTROL(!h.cek(x));
    KONTROL(h.it(1) && h.it(2) && h.it(3));
    KONTROL(h.dolu());
    KONTROL(!h.it(4));                   // dolu: yeni reddedilir
    KONTROL(h.cek(x) && x == 1);         // en eski önce çıkar
    KONTROL_ESIT(std::size_t{2}, h.boyut());

    kontrol::baslik("dolanma (wrap-around)");
    KONTROL(h.it(4) && h.it(5) == false); // 2,3,4 → dolu
    KONTROL(h.cek(x) && x == 2);
    KONTROL(h.it(5));
    int s[3] = {0, 0, 0};
    KONTROL(h.cek(s[0]) && h.cek(s[1]) && h.cek(s[2]));
    KONTROL(s[0] == 3 && s[1] == 4 && s[2] == 5);
    KONTROL(h.bos());
    for (int tur = 0; tur < 10; ++tur) { h.it(tur); h.cek(x); }  // indeksler defalarca dolanır
    KONTROL(x == 9 && h.bos());

    kontrol::baslik("üstüne yaz: en yeniler kalır");
    HalkaTampon k(4);
    int dusen = 0;
    for (int kare = 1; kare <= 10; ++kare)
        if (k.ustune_yaz(kare)) ++dusen;
    KONTROL_ESIT(6, dusen);
    KONTROL_ESIT(std::size_t{4}, k.boyut());
    std::vector<int> kalan;
    while (k.cek(x)) kalan.push_back(x);
    KONTROL((kalan == std::vector<int>{7, 8, 9, 10}));

    HalkaTampon bir(1);
    KONTROL(!bir.ustune_yaz(5));
    KONTROL(bir.ustune_yaz(6));
    KONTROL(bir.cek(x) && x == 6);

    bool firladi = false;
    try { HalkaTampon sifir(0); } catch (const std::invalid_argument&) { firladi = true; }
    KONTROL(firladi);

    kontrol::baslik("atomic sayaçlar: 4 thread");
    KareIstatistik ist;
    {
        std::vector<std::thread> th;
        for (int t = 0; t < 4; ++t)
            th.emplace_back([&ist] {
                for (int i = 0; i < 100'000; ++i) {
                    ist.kare_geldi();
                    if (i % 4 == 0) ist.kare_dustu();
                }
            });
        for (auto& t : th) t.join();
    }
    KONTROL_ESIT(std::uint64_t{400'000}, ist.gelen());
    KONTROL_ESIT(std::uint64_t{100'000}, ist.dusen());

    return kontrol::sonuc();
}
