
#include "cozum.hpp"
#include <stdexcept>
#include <algorithm>

// Kurucu
Goruntu::Goruntu(
    int genislik,
    int yukseklik,
    std::uint8_t baslangic
)
    : genislik_(genislik),
      yukseklik_(yukseklik)
{
    // Önce boyutları kontrol et
    if (genislik <= 0 || yukseklik <= 0) {
        throw std::invalid_argument("Boyut pozitif olmali");
    }

    // Görüntü belleğini oluştur
    std::size_t toplam = 
        static_cast<std::size_t>(genislik_) *
        static_cast<std::size_t>(yukseklik_);

    veri_.assign(toplam, baslangic);
}

// Koordinat görüntünün içinde mi?
bool Goruntu::icinde_mi(int x, int y) const {
    return x >= 0 &&
           y >= 0 &&
           x < genislik_ &&
           y < yukseklik_;
}

// 2B koordinatı 1B indeksine dönüştür
std::size_t Goruntu::indeks(int x, int y) const {
    return static_cast<std::size_t>(y) * genislik_ + x;
}

// Sadece okuma yapan at
std::uint8_t Goruntu::at(int x, int y) const {
    if (!icinde_mi(x, y)) {
        throw std::out_of_range("Piksel koordinati goruntu disinda");
    }

    return veri_[indeks(x, y)];
}

// Okuma ve değiştirme yapan at
std::uint8_t& Goruntu::at(int x, int y) {
    if (!icinde_mi(x, y)) {
        throw std::out_of_range("Piksel koordinati goruntu disinda");
    }

    return veri_[indeks(x, y)];
}

// Bütün pikselleri aynı değere getir
void Goruntu::doldur(std::uint8_t deger) {
    std::fill(veri_.begin(), veri_.end(), deger);
}
