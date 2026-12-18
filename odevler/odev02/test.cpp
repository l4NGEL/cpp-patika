#include "cozum.hpp"
#include "kontrol.hpp"

using Dizi = std::vector<std::uint8_t>;

int main() {
    kontrol::baslik("takas");
    int a = 3, b = 8;
    takas(a, b);
    KONTROL_ESIT(8, a);
    KONTROL_ESIT(3, b);

    kontrol::baslik("parlaklik_ekle (yerinde)");
    Dizi p = {0, 100, 250};
    parlaklik_ekle(p, 10);
    KONTROL(p == Dizi({10, 110, 255}));  // 250 + 10 = 255, 4 değil
    parlaklik_ekle(p, -20);
    KONTROL(p == Dizi({0, 90, 235}));  // 10 - 20 = 0, 246 değil
    Dizi bos;
    parlaklik_ekle(bos, 50);
    KONTROL(bos.empty());
    Dizi hepsi = {0, 128, 255};
    parlaklik_ekle(hepsi, 1000);
    KONTROL(hepsi == Dizi({255, 255, 255}));

    kontrol::baslik("parlaklik_eklenmis (orijinal değişmez)");
    const Dizi orijinal = {50, 200};
    const Dizi yeni = parlaklik_eklenmis(orijinal, 60);
    KONTROL(yeni == Dizi({110, 255}));
    KONTROL(orijinal == Dizi({50, 200}));
    KONTROL_ESIT(orijinal.size(), yeni.size());

    return kontrol::sonuc();
}
