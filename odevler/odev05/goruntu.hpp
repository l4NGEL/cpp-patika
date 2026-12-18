#pragma once
// Ödev 04'teki Goruntu sınıfının çalışan hâli. Senin çözümün buna benziyor mu, karşılaştır.
// Bugün bu dosyaya dokunma; tek başlık dosyası (header-only) olsun diye gövdeler burada.

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

class Goruntu {
public:
    Goruntu(int genislik, int yukseklik, std::uint8_t baslangic = 0)
        : genislik_(genislik), yukseklik_(yukseklik) {
        if (genislik <= 0 || yukseklik <= 0) throw std::invalid_argument("boyut pozitif olmalı");
        veri_.assign(static_cast<std::size_t>(genislik) * static_cast<std::size_t>(yukseklik),
                     baslangic);
    }

    int genislik() const { return genislik_; }
    int yukseklik() const { return yukseklik_; }

    bool icinde_mi(int x, int y) const {
        return x >= 0 && y >= 0 && x < genislik_ && y < yukseklik_;
    }

    std::uint8_t at(int x, int y) const {
        if (!icinde_mi(x, y)) throw std::out_of_range("piksel görüntünün dışında");
        return veri_[indeks(x, y)];
    }
    std::uint8_t& at(int x, int y) {
        if (!icinde_mi(x, y)) throw std::out_of_range("piksel görüntünün dışında");
        return veri_[indeks(x, y)];
    }

    void doldur(std::uint8_t deger) {
        for (auto& px : veri_) px = deger;
    }

    const std::vector<std::uint8_t>& veri() const { return veri_; }

private:
    std::size_t indeks(int x, int y) const {
        return static_cast<std::size_t>(y) * static_cast<std::size_t>(genislik_) +
               static_cast<std::size_t>(x);
    }

    int genislik_;
    int yukseklik_;
    std::vector<std::uint8_t> veri_;
};
