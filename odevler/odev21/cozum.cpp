#include "cozum.hpp"

#include <stdexcept>

// (void)... satırlarını kendi kodunu yazınca sil.

Zamanlayici::Zamanlayici() {
    // TODO: bas_'ı şimdiye ayarla
}

void Zamanlayici::sifirla() {
    // TODO
}

double Zamanlayici::gecen_ms() const {
    // TODO: (şimdi - bas_) → std::chrono::duration<double, std::milli>
    return -1.0;
}

double olc_ms(const std::function<void()>& f, int tekrar) {
    (void)f;
    (void)tekrar;
    // TODO
    return -1.0;
}

long long satir_satir_topla(const std::vector<int>& m, int satir, int sutun) {
    (void)m;
    (void)satir;
    (void)sutun;
    // TODO: for i { for j { m[i * sutun + j] } }
    return 0;
}

long long sutun_sutun_topla(const std::vector<int>& m, int satir, int sutun) {
    (void)m;
    (void)satir;
    (void)sutun;
    // TODO: for j { for i { m[i * sutun + j] } }
    return 0;
}
