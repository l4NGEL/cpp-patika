#pragma once

#include <cstddef>
#include <cstdint>

// new[] / delete[] ile belleği ELLE yöneten tampon.
// Gerçek kodda böyle yazılmaz (Ödev 07'de neden), ama mülakatta tam olarak bu sorulur.
class HamTampon {
public:
    explicit HamTampon(std::size_t boyut, std::uint8_t baslangic = 0);
    ~HamTampon();

    HamTampon(const HamTampon& diger);             // DERİN kopya: kendi belleğini ayır, içeriği kopyala
    HamTampon& operator=(const HamTampon& diger);  // derin kopya; a = a durumunda bozulmamalı

    std::size_t boyut() const { return boyut_; }
    std::uint8_t& operator[](std::size_t i) { return veri_[i]; }
    std::uint8_t operator[](std::size_t i) const { return veri_[i]; }
    const std::uint8_t* veri() const { return veri_; }

    // Şu an yaşayan HamTampon nesnesi sayısı. Kurucular artırır, yıkıcı azaltır.
    // Bir kapsam bitince 0'a dönmüyorsa bir yerde sayım (ve muhtemelen bellek) kaçıyor.
    static int canli_sayisi() { return canli_; }

private:
    std::size_t boyut_ = 0;
    std::uint8_t* veri_ = nullptr;
    static inline int canli_ = 0;
};
