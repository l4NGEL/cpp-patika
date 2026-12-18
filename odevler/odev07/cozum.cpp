#include "cozum.hpp"

// (void)... satırlarını kendi kodunu yazınca sil.

EsikDedektoru::EsikDedektoru(int esik) : esik_(esik) {}

std::string EsikDedektoru::ad() const {
    // TODO
    return "";
}

std::vector<Aralik> EsikDedektoru::tespit(const std::vector<int>& satir) const {
    (void)satir;
    // TODO
    return {};
}

TepeDedektoru::TepeDedektoru(int esik) : esik_(esik) {}

std::string TepeDedektoru::ad() const {
    // TODO
    return "";
}

std::vector<Aralik> TepeDedektoru::tespit(const std::vector<int>& satir) const {
    (void)satir;
    // TODO
    return {};
}

std::unique_ptr<Dedektor> dedektor_olustur(const std::string& tur, int esik) {
    (void)tur;
    (void)esik;
    // TODO: std::make_unique<...>(...)
    return nullptr;
}

int toplam_tespit(const std::vector<std::unique_ptr<Dedektor>>& dedektorler,
                  const std::vector<int>& satir) {
    (void)dedektorler;
    (void)satir;
    // TODO
    return -1;
}
