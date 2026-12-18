#pragma once

#include <cstdint>
#include <vector>

// a ile b'nin değerlerini değiştirir.
void takas(int& a, int& b);

// Dizinin kendisini değiştirir: her piksele miktar eklenir, sonuç 0..255'e kırpılır.
void parlaklik_ekle(std::vector<std::uint8_t>& p, int miktar);

// Orijinale dokunmaz; parlaklığı eklenmiş yeni bir dizi döndürür.
std::vector<std::uint8_t> parlaklik_eklenmis(const std::vector<std::uint8_t>& p, int miktar);
