#include "cozum.hpp"

// (void)... satırlarını kendi kodunu yazınca sil.

std::size_t Matris::indeks(int i, int j) const {
    (void)i;
    (void)j;
    // TODO: sınır dışındaysa std::out_of_range fırlat, değilse i * sutun_ + j döndür
    return 0;
}

double& Matris::operator()(int i, int j) {
    (void)i;
    (void)j;
    // TODO
    static double bos = 0.0;
    return bos;
}

double Matris::operator()(int i, int j) const {
    (void)i;
    (void)j;
    // TODO
    return 0.0;
}

Matris Matris::birim(int n) {
    // TODO
    return Matris(n, n);
}

Matris Matris::transpoz() const {
    // TODO
    return Matris(1, 1);
}

Matris operator+(const Matris& a, const Matris& b) {
    (void)b;
    // TODO
    return a;
}

Matris operator*(const Matris& a, const Matris& b) {
    (void)a;
    (void)b;
    // TODO
    return Matris(1, 1);
}

Matris operator*(double k, const Matris& a) {
    (void)k;
    // TODO
    return a;
}
