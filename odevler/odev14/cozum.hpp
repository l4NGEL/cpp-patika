#pragma once

#include <vector>

// Tek boyutlu Kalman filtresi. Model: hedef yerinde durur, ama her adımda Q varyanslı
// beklenmedik bir oynama olabilir. Sensör konumu R varyanslı gürültüyle ölçer.
struct Kalman1B {
    double x;  // tahmin
    double P;  // tahminin varyansı (belirsizlik)
    double Q;  // süreç gürültüsü varyansı
    double R;  // ölçüm gürültüsü varyansı

    // Zaman bir adım ilerledi: x aynı kalır, P büyür.
    void tahmin();

    // z ölçümüyle güncelle. Kullanılan Kalman kazancını (K) döndürür.
    double guncelle(double z);
};

// Her ölçüm için: tahmin(), sonra guncelle(z). Her adımdan sonraki x'leri sırayla döndürür.
std::vector<double> filtrele(Kalman1B kf, const std::vector<double>& olcumler);
