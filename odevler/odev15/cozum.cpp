#include "cozum.hpp"

// (void)... satırlarını kendi kodunu yazınca sil.
// Eigen sonuçlarını tutarken türü açık yaz, auto kullanma (Ödev 13'teki tuzak).

SabitHizKalman::SabitHizKalman(double dt, double ivme_sigma, double olcum_sigma) {
    (void)dt;
    (void)ivme_sigma;
    (void)olcum_sigma;
    // TODO: F_, Q_, H_, R_
}

void SabitHizKalman::baslat(const Olcum& z, double hiz_sigma) {
    (void)z;
    (void)hiz_sigma;
    // TODO: x_, P_
}

void SabitHizKalman::tahmin() {
    // TODO
}

void SabitHizKalman::guncelle(const Olcum& z) {
    (void)z;
    // TODO: y, S, K (son_K_), x_, P_ (Joseph)
}
