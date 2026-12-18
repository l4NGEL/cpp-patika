#include "cozum.hpp"

// (void)... satırlarını kendi kodunu yazınca sil.

HamTampon::HamTampon(std::size_t boyut, std::uint8_t baslangic) {
    (void)boyut;
    (void)baslangic;
    // TODO: boyut_ ve veri_'yi kur, her baytı baslangic yap, canli_'yi artır.
}

HamTampon::~HamTampon() {
    // TODO: belleği geri ver (delete mi, delete[] mi?), canli_'yi azalt.
}

HamTampon::HamTampon(const HamTampon& diger) {
    (void)diger;
    // TODO
}

HamTampon& HamTampon::operator=(const HamTampon& diger) {
    (void)diger;
    // TODO
    return *this;
}
