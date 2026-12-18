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

bool durum_mu(const IzDeposu& d, int id, IzDurumu beklenen) {
    const Iz* iz = d.bul(id);
    return iz != nullptr && iz->durum == beklenen;
}

int main() {
    const Kutu k{10, 10, 20, 20};

    kontrol::baslik("ekle: kimlikler 1'den başlar, aday olarak doğar");
    IzDeposu d(3, 2);
    const int a = d.ekle(k);
    const int b = d.ekle(Kutu{100, 100, 20, 20});
    KONTROL_ESIT(1, a);
    KONTROL_ESIT(2, b);
    KONTROL_ESIT(std::size_t{2}, d.boyut());
    KONTROL(durum_mu(d, a, IzDurumu::Yeni));
    KONTROL(d.bul(99) == nullptr);
    KONTROL(d.onayli_idler().empty());

    kontrol::baslik("isabet: onaylanma");
    d.isabet(a, Kutu{12, 10, 20, 20});
    KONTROL(durum_mu(d, a, IzDurumu::Yeni));     // 2 isabet < 3
    d.isabet(a, Kutu{14, 10, 20, 20});
    KONTROL(durum_mu(d, a, IzDurumu::Onayli));   // 3 isabet
    const Iz* iza = d.bul(a);
    KONTROL(iza != nullptr && iza->isabet == 3 && iza->yas == 3 && iza->kutu.x == 14.0);
    KONTROL(firlatir_mi<std::out_of_range>([&] { d.isabet(42, k); }));
    KONTROL(firlatir_mi<std::out_of_range>([&] { d.kacirdi(42); }));
    KONTROL(d.bul(42) == nullptr && d.boyut() == 2);   // aramak eleman eklememeli

    kontrol::baslik("aday iz kaçırılınca silinir");
    d.kacirdi(b);
    KONTROL_ESIT(1, d.temizle());
    KONTROL(d.bul(b) == nullptr);
    KONTROL_ESIT(std::size_t{1}, d.boyut());

    kontrol::baslik("onaylı iz: kayıp → geri dönüş (aynı kimlik)");
    d.kacirdi(a);
    d.kacirdi(a);
    KONTROL(durum_mu(d, a, IzDurumu::Kayip));
    KONTROL_ESIT(0, d.temizle());                // kayip 2 = max_kayip: henüz silinmez
    d.isabet(a, Kutu{20, 10, 20, 20});
    KONTROL(durum_mu(d, a, IzDurumu::Onayli));
    const Iz* donen = d.bul(a);
    KONTROL(donen != nullptr && donen->kayip == 0 && donen->yas == 6);
    KONTROL(d.onayli_idler() == std::vector<int>({1}));

    kontrol::baslik("onaylı iz: çok uzun kayıp → silinir");
    for (int i = 0; i < 3; ++i) d.kacirdi(a);   // kayip 3 > 2
    KONTROL_ESIT(1, d.temizle());
    KONTROL_ESIT(std::size_t{0}, d.boyut());

    kontrol::baslik("silinen kimlik tekrar kullanılmaz");
    KONTROL_ESIT(3, d.ekle(k));

    kontrol::baslik("temizle: dolaşırken çok sayıda silme");
    IzDeposu c(1, 0);   // onay 1: hemen onaylı; max_kayip 0: ilk kaçırmada silinir
    for (int i = 0; i < 1000; ++i) c.ekle(k);
    for (int id = 1; id <= 1000; ++id)
        if (id % 3 != 0) c.kacirdi(id);
    KONTROL_ESIT(667, c.temizle());
    KONTROL_ESIT(std::size_t{333}, c.boyut());
    const std::vector<int> kalan = c.onayli_idler();
    KONTROL(kalan.size() == 333 && kalan.front() == 3 && kalan.back() == 999);

    return kontrol::sonuc();
}
