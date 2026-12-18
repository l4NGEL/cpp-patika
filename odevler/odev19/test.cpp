#include <cmath>
#include <functional>

#include "cozum.hpp"
#include "kontrol.hpp"

// Sentetik sahne: t. karede hedeflerin kutuları (görünmeyen hedef listede yok).
using Sahne = std::function<std::vector<Kutu>(int t)>;

// Sahneyi kare kare koşturur, her karenin çıktısını döndürür.
std::vector<std::vector<IzCikti>> kostur(Takipci& tk, const Sahne& sahne, int kare_sayisi) {
    std::vector<std::vector<IzCikti>> sonuc;
    for (int t = 0; t < kare_sayisi; ++t) sonuc.push_back(tk.adim(sahne(t)));
    return sonuc;
}

std::vector<int> idler(const std::vector<IzCikti>& c) {
    std::vector<int> v;
    for (const IzCikti& i : c) v.push_back(i.id);
    return v;
}

// t. karede x = 50 + 4t'de, sağa giden 20×20 hedef
Kutu hedef(int t, double y = 100) { return merkezden(50 + 4.0 * t, y, 20, 20); }

int main() {
    kontrol::baslik("tek hedef: onaydan sonra hep aynı kimlik");
    {
        Takipci tk;
        const auto c = kostur(tk, [](int t) { return std::vector<Kutu>{hedef(t)}; }, 30);
        KONTROL(c[0].empty() && c[1].empty());                 // onay için 3 isabet gerek
        bool hep_bir = true;
        for (int t = 2; t < 30; ++t) hep_bir = hep_bir && idler(c[t]) == std::vector<int>({1});
        KONTROL(hep_bir);
        KONTROL_ESIT(std::size_t{1}, tk.iz_sayisi());
        if (!c[29].empty()) KONTROL_YAKIN(hedef(29).cx(), c[29][0].kutu.cx(), 2.0);
    }

    kontrol::baslik("tek karelik yanlış alarm ekrana çıkmaz");
    {
        Takipci tk;
        const auto c = kostur(tk, [](int t) {
            std::vector<Kutu> v{hedef(t)};
            if (t == 10) v.push_back(Kutu{300, 300, 20, 20});
            return v;
        }, 20);
        bool yalniz_bir = true;
        for (int t = 2; t < 20; ++t) yalniz_bir = yalniz_bir && idler(c[t]) == std::vector<int>({1});
        KONTROL(yalniz_bir);
        KONTROL_ESIT(std::size_t{1}, tk.iz_sayisi());          // aday iz kaçırınca silindi
    }

    kontrol::baslik("kısa örtülme (4 kare): tahminle devam, aynı kimlik");
    {
        Takipci tk;
        const auto c = kostur(tk, [](int t) {
            return (t >= 10 && t <= 13) ? std::vector<Kutu>{} : std::vector<Kutu>{hedef(t)};
        }, 25);
        KONTROL(c[11].empty() && c[13].empty());                // görünmüyorken ekranda değil
        KONTROL_ESIT(std::size_t{1}, tk.iz_sayisi());
        KONTROL(idler(c[14]) == std::vector<int>({1}));          // geri geldi: kimlik 1
        KONTROL(idler(c[24]) == std::vector<int>({1}));
    }

    kontrol::baslik("uzun örtülme (8 kare): iz silinir, yeni kimlik");
    {
        Takipci tk;
        const auto c = kostur(tk, [](int t) {
            return (t >= 10 && t <= 17) ? std::vector<Kutu>{} : std::vector<Kutu>{hedef(t)};
        }, 30);
        KONTROL(c[18].empty() && c[19].empty());                // yeni aday, onay bekliyor
        KONTROL(idler(c[20]) == std::vector<int>({2}));
        KONTROL(idler(c[29]) == std::vector<int>({2}));
    }

    kontrol::baslik("iki hedef: kimlikler karışmaz");
    {
        Takipci tk;
        const auto c = kostur(tk, [](int t) { return std::vector<Kutu>{hedef(t, 100), hedef(t, 200)}; }, 20);
        bool iki = true;
        for (int t = 2; t < 20; ++t) iki = iki && idler(c[t]) == std::vector<int>({1, 2});
        KONTROL(iki);
        if (c[19].size() == 2) {
            KONTROL_YAKIN(100.0, c[19][0].kutu.cy(), 1.0);       // 1 hep üstteki
            KONTROL_YAKIN(200.0, c[19][1].kutu.cy(), 1.0);
        }
    }

    kontrol::baslik("ayar: onay_isabet = 1 → hemen ekranda");
    {
        TakipAyari a;
        a.onay_isabet = 1;
        Takipci tk(a);
        KONTROL(idler(tk.adim({hedef(0)})) == std::vector<int>({1}));
    }

    return kontrol::sonuc();
}
