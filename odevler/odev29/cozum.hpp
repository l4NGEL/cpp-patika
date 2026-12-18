#pragma once

#include <vector>

struct Kutu {
    int x, y, w, h;
};

// Bu ödevin cozum.cpp'si BİLEREK BOZUK. Her fonksiyonda bir hata var. Görevin hataları bulup düzeltmek.
// Fonksiyonların NE yapması gerektiği aşağıda yazıyor; buna dokunma.

// Ortalama (ondalıklı). Boş vektörde std::invalid_argument.
double ortalama(const std::vector<int>& v);

// v'nin son n elemanı (sırası korunarak). n > boyut ise hepsi.
std::vector<int> son_n(const std::vector<int>& v, int n);

// Alanı en büyük kutunun alanını bul, SONRA `yeni`yi v'ye ekle; bulunan alanı döndür.
int en_buyuk_alan_sonra_ekle(std::vector<Kutu>& v, Kutu yeni);

// s'nin ters çevrilmiş kopyası, new[] ile ayrılmış, sonu '\0'. Çağıran delete[] ile siler.
char* ters_kopya(const char* s);

// v'de esik'ten büyük kaç eleman var.
int esik_ustu_say(const std::vector<int>& v, int esik);

// Sıralı v'de x'in indeksi (ikili arama). Yoksa -1.
int ikili_ara(const std::vector<int>& v, int x);
