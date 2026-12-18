#include "cozum.hpp"

#include <utility>  // std::move

// (void)... satırlarını kendi kodunu yazınca sil.

Kare::Kare(int id, std::size_t boyut) {
    (void)id;
    (void)boyut;
    // TODO (ilklendirme listesini kullan)
}

Kare::Kare(const Kare& diger) {
    (void)diger;
    // TODO
}

Kare& Kare::operator=(const Kare& diger) {
    (void)diger;
    // TODO
    return *this;
}

Kare::Kare(Kare&& diger) {
    (void)diger;
    // TODO
}

Kare& Kare::operator=(Kare&& diger) {
    (void)diger;
    // TODO
    return *this;
}

Kare kare_uret(int id, std::size_t boyut) {
    (void)id;
    (void)boyut;
    // TODO
    return Kare(-1, 0);
}

std::vector<Kare> kareleri_topla(int adet, std::size_t boyut) {
    (void)adet;
    (void)boyut;
    // TODO
    return {};
}
