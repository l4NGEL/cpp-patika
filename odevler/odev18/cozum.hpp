#pragma once

#include <utility>
#include <vector>

#include "kutu.hpp"

using Matris = std::vector<std::vector<double>>;   // M[iz][tespit]

struct Eslestirme {
    std::vector<std::pair<int, int>> ciftler;   // (iz indeksi, tespit indeksi), iz indeksine göre sıralı
    std::vector<int> esiz_izler;                // küçükten büyüğe
    std::vector<int> esiz_tespitler;            // küçükten büyüğe
};

// M[i][j] = iou(izler[i], tespitler[j])
Matris iou_matrisi(const std::vector<Kutu>& izler, const std::vector<Kutu>& tespitler);

// Global açgözlü: kullanılmamış hücreler arasından en büyüğü seç, satırını ve sütununu kapat, tekrarla.
// Değer min_iou'dan küçükse eşleşmez (min_iou'ya eşitse eşleşir).
// iz_sayisi ve tespit_sayisi ayrıca veriliyor: matris boşken bile esiz listeleri doğru olsun diye.
Eslestirme acgozlu(const Matris& M, int iz_sayisi, int tespit_sayisi, double min_iou);

// iou_matrisi + acgozlu
Eslestirme eslestir(const std::vector<Kutu>& izler, const std::vector<Kutu>& tespitler, double min_iou);
