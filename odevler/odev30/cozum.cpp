#include "cozum.hpp"

// Kurallar (GOREV.md): eski ödevlere, kartlara ve internete bakma. Saat tut. Bitince sesli anlat.
// (void)... satırlarını kendi kodunu yazınca sil.

double iou(const Kutu& a, const Kutu& b) {
    (void)a;
    (void)b;
    return -1.0;
}

std::vector<int> nms(const std::vector<Tespit>& tespitler, double esik) {
    (void)tespitler;
    (void)esik;
    return {-1};
}

Kalman::Kalman(double dt, double q, double r) : R_(r) {
    (void)dt;
    (void)q;
    F_.setZero();
    Q_.setZero();
    P_.setZero();
    H_.setZero();
    x_.setZero();
}

void Kalman::baslat(double konum, double varyans) {
    (void)konum;
    (void)varyans;
}

void Kalman::tahmin() {}

void Kalman::guncelle(double z) { (void)z; }

void IntKuyruk::koy(int deger) { (void)deger; }

bool IntKuyruk::al(int& cikti) {
    (void)cikti;
    return false;
}

void IntKuyruk::kapat() {}
