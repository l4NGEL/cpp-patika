#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

// Tek kanallı (gri) 8 bit görüntü. Bellekte satır-öncelikli: (x, y) -> y * genislik + x
class Goruntu {
public:
    // genislik veya yukseklik <= 0 ise std::invalid_argument fırlatır.
    Goruntu(int genislik, int yukseklik, std::uint8_t baslangic = 0);

    int genislik() const { return genislik_; }
    int yukseklik() const { return yukseklik_; }

    bool icinde_mi(int x, int y) const;

    // Dışarıdaysa std::out_of_range fırlatır.
    std::uint8_t at(int x, int y) const;  // okumak için
    std::uint8_t& at(int x, int y);       // yazmak için: g.at(2, 1) = 255;

    void doldur(std::uint8_t deger);

    // Ham bellek (yalnız okumak için). Testler satır-öncelikli düzeni buradan kontrol ediyor.
    const std::vector<std::uint8_t>& veri() const { return veri_; }

private:
    std::size_t indeks(int x, int y) const;  // sınır kontrolü YAPMAZ

    int genislik_;
    int yukseklik_;
    std::vector<std::uint8_t> veri_;
};
