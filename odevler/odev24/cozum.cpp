#include "cozum.hpp"

#include <stdexcept>

// (void)... satırlarını kendi kodunu yazınca sil.

HalkaTampon::HalkaTampon(std::size_t kapasite) {
    (void)kapasite;
    // TODO: 0 ise fırlat; veri_'yi kapasite kadar boyutlandır
}

bool HalkaTampon::it(int deger) {
    (void)deger;
    // TODO
    return false;
}

bool HalkaTampon::ustune_yaz(int deger) {
    (void)deger;
    // TODO: doluysa önce en eskiyi düşür (bas_ ilerler), sonra yaz
    return false;
}

bool HalkaTampon::cek(int& cikti) {
    (void)cikti;
    // TODO
    return false;
}

std::size_t HalkaTampon::boyut() const { return 999; }      // TODO
std::size_t HalkaTampon::kapasite() const { return 999; }   // TODO
bool HalkaTampon::bos() const { return false; }             // TODO
bool HalkaTampon::dolu() const { return false; }            // TODO

void KareIstatistik::kare_geldi() {
    // TODO
}

void KareIstatistik::kare_dustu() {
    // TODO
}

std::uint64_t KareIstatistik::gelen() const { return 0; }  // TODO
std::uint64_t KareIstatistik::dusen() const { return 0; }  // TODO
