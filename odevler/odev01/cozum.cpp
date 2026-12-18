//Fonksiyonların gerçekte ne yapacağını yazar.
#include "cozum.hpp"

double ortalama(std::vector<int> pikseller) {
    if (pikseller.empty()) {
        return 0.0;
    }

    int toplam = 0;

    for (int deger : pikseller) {
        toplam += deger;
    }
//Ortalama hesaplama
//pikseller.size():Vector içerisindeki eleman sayısını verir.
//static_cast<double>(toplam):Toplam değişkenini double türüne dönüştürür.
    return static_cast<double>(toplam) / pikseller.size();
}

int en_parlak(std::vector<int> pikseller) {
    if (pikseller.empty()) {
        return -1;
    }

    int en_buyuk = pikseller[0];

    for (int deger : pikseller) {
        if (deger > en_buyuk) {
            en_buyuk = deger;
        }
    }

    return en_buyuk;
}

std::size_t en_parlak_konum(std::vector<int> pikseller) {
    if (pikseller.empty()) {
        return 0;
    }

    int en_buyuk = pikseller[0];
//std::vector, "std isim alanındaki vector" demektir.
    std::size_t konum = 0;

    for (std::size_t i = 1; i < pikseller.size(); ++i) {
        if (pikseller[i] > en_buyuk) {
            en_buyuk = pikseller[i];
            konum = i;
        }
    }

    return konum;
}

int esik_ustu_say(std::vector<int> pikseller, int esik) {
    int sayac = 0;

    for (int deger : pikseller) {
        if (deger > esik) {
            ++sayac;
        }
    }

    return sayac;
}