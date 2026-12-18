#pragma once

#include <array>

// Boyutu derleme zamanında bilinen matris. Veri nesnenin içinde, satır-öncelikli.
// Şablon olduğu için bütün gövdeler BU dosyada olmalı.
template <int R, int C>
struct Mat {
    static_assert(R > 0 && C > 0, "boyut pozitif olmalı");

    std::array<double, R * C> v{};  // {} → hepsi 0 ile başlar

    double& operator()(int i, int j) { return v[i * C + j]; }        // hazır
    double operator()(int i, int j) const { return v[i * C + j]; }   // hazır

    // Kare matris için birim matris.
    static Mat birim() {
        static_assert(R == C, "birim() yalnız kare matriste var");
        Mat s{};
        // TODO
        return s;
    }

    // R×C → C×R
    Mat<C, R> transpoz() const {
        Mat<C, R> s{};
        // TODO
        return s;
    }
};

// Aynı boyuttaki iki matrisin toplamı.
template <int R, int C>
Mat<R, C> operator+(const Mat<R, C>& a, const Mat<R, C>& b) {
    Mat<R, C> s{};
    (void)a;
    (void)b;
    // TODO
    return s;
}

// (R×K) · (K×C) = (R×C). İç boyut K iki tarafta aynı olmazsa şablon eşleşmez → derlenmez.
template <int R, int K, int C>
Mat<R, C> operator*(const Mat<R, K>& a, const Mat<K, C>& b) {
    Mat<R, C> s{};
    (void)a;
    (void)b;
    // TODO
    return s;
}

// 2B dönme matrisi (radyan). Şablon değil, gövdesi cozum.cpp'de.
Mat<2, 2> donme(double aci_rad);
