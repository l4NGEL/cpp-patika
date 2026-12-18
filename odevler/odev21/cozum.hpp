#pragma once

#include <chrono>
#include <functional>
#include <vector>

// Kronometre: kurulduğu andan (ya da son sifirla()'dan) bu yana geçen süre.
// std::chrono::steady_clock kullan: geri gitmez (system_clock saat ayarıyla geri gidebilir).
class Zamanlayici {
public:
    Zamanlayici();
    void sifirla();
    double gecen_ms() const;

private:
    std::chrono::steady_clock::time_point bas_;
};

// f'yi `tekrar` kez çalıştır, her çalışmanın süresini ölç, EN KISA olanı ms olarak döndür.
// (En kısa: işletim sisteminin araya girdiği yavaş koşuları eler.) tekrar < 1 ise std::invalid_argument.
double olc_ms(const std::function<void()>& f, int tekrar = 3);

// satir × sutun boyutlu matris, satır satır tek vektörde: eleman (i, j) = m[i * sutun + j].
// İkisi de bütün elemanların toplamını verir; tek fark dolaşma sırası.
long long satir_satir_topla(const std::vector<int>& m, int satir, int sutun);  // önce j döner
long long sutun_sutun_topla(const std::vector<int>& m, int satir, int sutun);  // önce i döner
