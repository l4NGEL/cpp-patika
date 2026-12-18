//Fonksiyonların nasıl kullanılacağını bildirir.
#pragma once

#include <cstddef>
#include <vector>
// Piksellerin ortalaması. Boş dizide 0.0.
double ortalama(std::vector<int> pikseller);

// En büyük piksel değeri. Boş dizide -1.
int en_parlak(std::vector<int> pikseller);

// En büyük değerin ilk geçtiği indeks. Boş dizide 0.
std::size_t en_parlak_konum(std::vector<int> pikseller);

// Değeri esik'ten kesin büyük olan piksel sayısı.
int esik_ustu_say(std::vector<int> pikseller, int esik);
