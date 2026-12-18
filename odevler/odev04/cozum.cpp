#include "cozum.hpp"

#include <stdexcept>

// (void)... satırlarını kendi kodunu yazınca sil.

Goruntu::Goruntu(int genislik, int yukseklik, std::uint8_t baslangic)
    : genislik_(genislik), yukseklik_(yukseklik) {
    (void)baslangic;
    // TODO: önce boyutu kontrol et, sonra veri_'yi kur.
    // (İstersen veri_'yi de yukarıdaki ilklendirme listesinde kurabilirsin; ama o zaman
    //  kontrol nerede yapılmalı? Düşün.)
}

bool Goruntu::icinde_mi(int x, int y) const {
    (void)x;
    (void)y;
    // TODO
    return false;
}

std::size_t Goruntu::indeks(int x, int y) const {
    (void)x;
    (void)y;
    // TODO
    return 0;
}

std::uint8_t Goruntu::at(int x, int y) const {
    (void)x;
    (void)y;
    // TODO
    return 0;
}

std::uint8_t& Goruntu::at(int x, int y) {
    (void)x;
    (void)y;
    // TODO: şimdilik derlensin diye geçici bir değişken döndürüyoruz. Bunu sil.
    static std::uint8_t gecici = 0;
    return gecici;
}

void Goruntu::doldur(std::uint8_t deger) {
    (void)deger;
    // TODO
}
