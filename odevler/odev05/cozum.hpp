#pragma once

#include <cstdint>

#include "goruntu.hpp"

// 3x3 ortalama (kutu) filtresi. Girdiyi değiştirmez, aynı boyda yeni görüntü döndürür.
// Kenarda yalnız görüntünün İÇİNDE kalan komşuların ortalaması alınır.
// Sonuç en yakın tamsayıya yuvarlanır (x.5 yukarı).
Goruntu ortalama_filtre3(const Goruntu& g);

// Değeri esik'ten kesin büyük olan piksel 255, diğerleri 0. Aynı boyda yeni görüntü.
Goruntu esikle(const Goruntu& g, std::uint8_t esik);

// 255 olan piksel sayısı.
int beyaz_say(const Goruntu& g);
