#include <algorithm>
#include <cmath>
#include <thread>
#include <vector>

#include "bekci.hpp"
#include "cozum.hpp"
#include "kontrol.hpp"

int main() {
    kontrol::Bekci bekci(20);

    kontrol::baslik("1. IoU");
    KONTROL_YAKIN(1.0, iou({0, 0, 10, 10}, {0, 0, 10, 10}), 1e-12);
    KONTROL_YAKIN(25.0 / 175.0, iou({0, 0, 10, 10}, {5, 5, 10, 10}), 1e-12);
    KONTROL_YAKIN(0.0, iou({0, 0, 10, 10}, {10, 0, 10, 10}), 1e-12);   // yalnız kenar değiyor
    KONTROL_YAKIN(0.0, iou({0, 0, 10, 10}, {50, 50, 5, 5}), 1e-12);
    KONTROL_YAKIN(0.0, iou({0, 0, 0, 0}, {0, 0, 0, 0}), 1e-12);       // sıfıra bölme yok

    kontrol::baslik("2. NMS");
    const std::vector<Tespit> t = {
        {{0, 0, 10, 10}, 0.6},
        {{1, 1, 10, 10}, 0.9},     // 0 ile çok örtüşüyor, daha yüksek skor
        {{50, 50, 10, 10}, 0.7},
        {{51, 50, 10, 10}, 0.65},  // 2 ile örtüşüyor
        {{100, 0, 10, 10}, 0.3},
    };
    KONTROL((nms(t, 0.5) == std::vector<int>{1, 2, 4}));
    KONTROL((nms(t, 0.99) == std::vector<int>{1, 2, 3, 0, 4}));
    KONTROL(nms({}, 0.5).empty());

    kontrol::baslik("3. Kalman: elle hesaplanan bir adım");
    Kalman k(1.0, 0.0, 1.0);
    k.baslat(0.0, 100.0);
    k.tahmin();
    KONTROL_YAKIN(200.0, k.P()(0, 0), 1e-9);
    KONTROL_YAKIN(100.0, k.P()(0, 1), 1e-9);
    k.guncelle(10.0);
    KONTROL_YAKIN(2000.0 / 201.0, k.konum(), 1e-9);
    KONTROL_YAKIN(1000.0 / 201.0, k.hiz(), 1e-9);
    KONTROL_YAKIN(200.0 / 201.0, k.P()(0, 0), 1e-9);
    KONTROL_YAKIN(k.P()(0, 1), k.P()(1, 0), 1e-12);   // P simetrik kalır

    kontrol::baslik("3. Kalman: Q ve yakınsama");
    Kalman q(0.5, 2.0, 1.0);
    q.baslat(0.0, 1.0);
    q.tahmin();
    // P = F P Fᵀ + Q, Q = 2·[[0.5⁴/4, 0.5³/2], [0.5³/2, 0.5²]]
    KONTROL_YAKIN(1.0 + 0.25 + 2.0 * 0.0625 / 4.0, q.P()(0, 0), 1e-9);
    KONTROL_YAKIN(0.5 + 2.0 * 0.125 / 2.0, q.P()(0, 1), 1e-9);
    Kalman iz(1.0, 0.01, 4.0);
    iz.baslat(0.0, 100.0);
    for (int s = 1; s <= 60; ++s) {
        iz.tahmin();
        const double gurultu = ((s * 7) % 5 - 2) * 0.8;   // −1.6 .. 1.6, deterministik
        iz.guncelle(3.0 * s + gurultu);                  // gerçek: konum 3t, hız 3
    }
    KONTROL(std::fabs(iz.hiz() - 3.0) < 0.15);
    KONTROL(std::fabs(iz.konum() - 180.0) < 1.5);
    KONTROL(iz.P()(0, 0) < 4.0);                         // ölçüm gürültüsünden (R=4) daha emin

    kontrol::baslik("4. kuyruk: 2 üretici, 2 tüketici");
    IntKuyruk kq;
    long long toplam1 = 0, toplam2 = 0;
    std::thread c1([&] { int d; while (kq.al(d)) toplam1 += d; });
    std::thread c2([&] { int d; while (kq.al(d)) toplam2 += d; });
    std::thread p1([&] { for (int i = 1; i <= 5000; ++i) kq.koy(i); });
    std::thread p2([&] { for (int i = 5001; i <= 10000; ++i) kq.koy(i); });
    p1.join();
    p2.join();
    kq.kapat();
    c1.join();
    c2.join();
    KONTROL_ESIT(10000LL * 10001 / 2, toplam1 + toplam2);

    return kontrol::sonuc();
}
