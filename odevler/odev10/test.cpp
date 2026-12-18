#include "cozum.hpp"
#include "kontrol.hpp"

// Testte tespitleri güvenleriyle tanıyoruz.
std::vector<double> guvenler(const std::vector<Tespit>& t) {
    std::vector<double> g;
    for (const auto& d : t) g.push_back(d.guven);
    return g;
}

int main() {
    kontrol::baslik("aynı hedefe üç kutu");
    // A ile B neredeyse aynı yer (IoU 0.82), C uzakta
    const std::vector<Tespit> uc = {
        {1, 0, 10, 10, 0.8, 0},    // B
        {20, 20, 10, 10, 0.7, 0},  // C
        {0, 0, 10, 10, 0.9, 0},    // A
    };
    KONTROL(guvenler(nms(uc, 0.5)) == std::vector<double>({0.9, 0.7}));
    KONTROL(guvenler(nms(uc, 0.9)) == std::vector<double>({0.9, 0.8, 0.7}));  // eşik yüksek: hepsi kalır

    kontrol::baslik("zincir: bastırılan kutu kimseyi bastırmaz");
    // IoU(A,B)=0.43, IoU(B,C)=0.43, IoU(A,C)=0.11. A, B'yi bastırır. B gittiği için C kalmalı.
    const std::vector<Tespit> zincir = {
        {0, 0, 10, 10, 0.9, 0},  // A
        {4, 0, 10, 10, 0.8, 0},  // B
        {8, 0, 10, 10, 0.7, 0},  // C
    };
    KONTROL(guvenler(nms(zincir, 0.4)) == std::vector<double>({0.9, 0.7}));

    kontrol::baslik("farklı sınıflar birbirini bastırmaz");
    const std::vector<Tespit> iki_sinif = {
        {0, 0, 10, 10, 0.9, 0},  // drone
        {0, 0, 10, 10, 0.6, 1},  // aynı yerde kuş
        {1, 0, 10, 10, 0.5, 1},  // kuşun kopyası
    };
    KONTROL(guvenler(nms(iki_sinif, 0.5)) == std::vector<double>({0.9, 0.6}));

    kontrol::baslik("sınır: IoU eşiğe tam eşitse bastırılmaz");
    const std::vector<Tespit> sinir = {
        {0, 0, 10, 10, 0.9, 0},
        {5, 0, 10, 10, 0.8, 0},  // IoU = 50 / 150 = 1/3
    };
    KONTROL_ESIT(std::size_t{2}, nms(sinir, 1.0 / 3.0).size());
    KONTROL_ESIT(std::size_t{1}, nms(sinir, 0.3).size());

    kontrol::baslik("kenar durumlar");
    KONTROL(nms({}, 0.5).empty());
    KONTROL_ESIT(std::size_t{1}, nms({{0, 0, 10, 10, 0.4, 2}}, 0.5).size());

    return kontrol::sonuc();
}
