#include <utility>

#include "cozum.hpp"
#include "kontrol.hpp"

int main() {
    kontrol::baslik("kopya");
    Kare::sayaclari_sifirla();
    Kare a(1, 1000);
    KONTROL_ESIT(1, a.id());
    KONTROL_ESIT(std::size_t{1000}, a.boyut());
    Kare b = a;
    KONTROL_ESIT(1, Kare::kopya_sayisi());
    KONTROL_ESIT(std::size_t{1000}, b.boyut());
    KONTROL_ESIT(std::size_t{1000}, a.boyut());  // kopyadan sonra kaynak sağlam
    Kare b2(9, 1);
    b2 = a;
    KONTROL_ESIT(2, Kare::kopya_sayisi());
    KONTROL_ESIT(1, b2.id());

    kontrol::baslik("taşıma");
    Kare c = std::move(a);
    KONTROL_ESIT(2, Kare::kopya_sayisi());  // taşıma kopya değildir
    KONTROL_ESIT(1, Kare::tasima_sayisi());
    KONTROL_ESIT(std::size_t{1000}, c.boyut());
    KONTROL_ESIT(std::size_t{0}, a.boyut());  // taşınan nesnenin tamponu boşaldı
    Kare d(7, 5);
    d = std::move(c);
    KONTROL_ESIT(2, Kare::tasima_sayisi());
    KONTROL_ESIT(std::size_t{1000}, d.boyut());
    KONTROL_ESIT(1, d.id());

    kontrol::baslik("fonksiyondan döndürmek (RVO)");
    Kare::sayaclari_sifirla();
    Kare e = kare_uret(5, 10);
    KONTROL_ESIT(5, e.id());
    KONTROL_ESIT(std::size_t{10}, e.boyut());
    KONTROL_ESIT(0, Kare::kopya_sayisi());

    kontrol::baslik("vector'e doldurmak");
    Kare::sayaclari_sifirla();
    const std::vector<Kare> v = kareleri_topla(10, 50);
    KONTROL_ESIT(std::size_t{10}, v.size());
    if (v.size() == 10) KONTROL_ESIT(9, v[9].id());
    KONTROL_ESIT(0, Kare::kopya_sayisi());

    kontrol::baslik("vector büyürken: noexcept");
    Kare::sayaclari_sifirla();
    std::vector<Kare> w;  // reserve YOK: vector büyüdükçe elemanları yeni belleğe aktarır
    for (int i = 0; i < 20; ++i) w.push_back(Kare(i, 10));
    KONTROL_ESIT(0, Kare::kopya_sayisi());  // aktarırken taşıdı mı, kopyaladı mı?

    return kontrol::sonuc();
}
