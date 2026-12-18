#pragma once

#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <vector>

// Boyutu çalışırken belirlenen, double tutan matris. Veri satır-öncelikli:
// (i, j) elemanı veri_[i * sutun_ + j].
class Matris {
public:
    // satir × sutun, her eleman `deger`. (Hazır.)
    Matris(int satir, int sutun, double deger = 0.0)
        : satir_(satir), sutun_(sutun), veri_(boyut_kontrol(satir, sutun), deger) {}

    // Satır satır değerlerle: Matris m(2, 3, {1, 2, 3,
    //                                          4, 5, 6});
    // Sayı tutmazsa std::invalid_argument. (Hazır.)
    Matris(int satir, int sutun, std::initializer_list<double> degerler)
        : satir_(satir), sutun_(sutun), veri_(degerler) {
        if (veri_.size() != boyut_kontrol(satir, sutun))
            throw std::invalid_argument("değer sayısı satir*sutun değil");
    }

    int satir() const { return satir_; }
    int sutun() const { return sutun_; }

    // (i, j) elemanı. Dışarıdaysa std::out_of_range.
    double& operator()(int i, int j);        // yazmak için
    double operator()(int i, int j) const;   // const nesneden okumak için

    static Matris birim(int n);   // n×n birim matris
    Matris transpoz() const;      // satır ↔ sütun

private:
    static std::size_t boyut_kontrol(int satir, int sutun) {
        if (satir <= 0 || sutun <= 0) throw std::invalid_argument("boyut pozitif olmalı");
        return static_cast<std::size_t>(satir) * static_cast<std::size_t>(sutun);
    }
    std::size_t indeks(int i, int j) const;  // sınırı kontrol edip veri_ indeksini döndürür

    int satir_;
    int sutun_;
    std::vector<double> veri_;
};

// a + b. Boyutlar farklıysa std::invalid_argument.
Matris operator+(const Matris& a, const Matris& b);

// a * b. a.sutun() != b.satir() ise std::invalid_argument. Sonuç a.satir() × b.sutun().
Matris operator*(const Matris& a, const Matris& b);

// k * a: her elemanı k ile çarp.
Matris operator*(double k, const Matris& a);
