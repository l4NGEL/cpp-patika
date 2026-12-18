#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

// Kameradan gelen bir kare: kimlik numarası + büyük bir piksel tamponu.
// Kopyalanması pahalı, taşınması ucuz olmalı. Sayaçlar kaç kez kopyalandığını/taşındığını sayar.
class Kare {
public:
    Kare(int id, std::size_t boyut);  // boyut kadar 0 bayt

    Kare(const Kare& diger);             // kopya: kopya_ sayacını artırır
    Kare& operator=(const Kare& diger);  // kopya: kopya_ sayacını artırır
    Kare(Kare&& diger);                  // taşıma: tasima_ sayacını artırır
    Kare& operator=(Kare&& diger);       // taşıma: tasima_ sayacını artırır
    ~Kare() = default;

    int id() const { return id_; }
    std::size_t boyut() const { return veri_.size(); }

    static int kopya_sayisi() { return kopya_; }
    static int tasima_sayisi() { return tasima_; }
    static void sayaclari_sifirla() { kopya_ = 0; tasima_ = 0; }

private:
    int id_ = -1;
    std::vector<std::uint8_t> veri_;
    static inline int kopya_ = 0;
    static inline int tasima_ = 0;
};

// İçeride yerel bir Kare oluşturup döndürür.
Kare kare_uret(int id, std::size_t boyut);

// id'leri 0..adet-1 olan kareleri bir vector'de toplar. HİÇ kopya yapılmamalı.
std::vector<Kare> kareleri_topla(int adet, std::size_t boyut);
