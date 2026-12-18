#include <cmath>

#include "cozum.hpp"
#include "kontrol.hpp"

using V = Eigen::Vector2d;

int main() {
    kontrol::baslik("eksen hizalı S");
    Eigen::Matrix2d S;
    S << 4, 0,
         0, 1;
    KONTROL_YAKIN(1.0, mahalanobis2(V(2, 0), S), 1e-12);   // yatayda belirsizlik büyük
    KONTROL_YAKIN(4.0, mahalanobis2(V(0, 2), S), 1e-12);   // dikeyde aynı fark daha şüpheli
    KONTROL_YAKIN(0.0, mahalanobis2(V(0, 0), S), 1e-12);
    KONTROL_YAKIN(16.0, mahalanobis2(V(2, 2), 0.5 * Eigen::Matrix2d::Identity()), 1e-12);  // S = 0.5·I → d² = |y|²/0.5 = 8/0.5

    kontrol::baslik("eğik S (ilişkili belirsizlik)");
    Eigen::Matrix2d E;
    E << 5, 4,
         4, 5;   // 45° doğrultusunda uzun bir elips
    // Aynı Öklid uzunluğu (√2), farklı yönler:
    KONTROL_YAKIN(2.0 / 9.0, mahalanobis2(V(1, 1), E), 1e-12);    // elipsin uzun ekseni boyunca
    KONTROL_YAKIN(2.0, mahalanobis2(V(1, -1), E), 1e-12);         // kısa ekseni boyunca: 9 kat şüpheli

    kontrol::baslik("kapı");
    const V tahmin(100, 50);
    KONTROL(kapida_mi(V(104, 50), tahmin, S));                // d² = 16/4 = 4  ≤ 9.21
    KONTROL(!kapida_mi(V(100, 54), tahmin, S));               // d² = 16/1 = 16 > 9.21
    KONTROL(kapida_mi(V(100, 53), tahmin, S));                // d² = 9 ≤ 9.21
    KONTROL(!kapida_mi(V(100, 53), tahmin, S, KAPI_95));      // 9 > 5.99
    KONTROL(kapida_mi(V(100, 50), tahmin, S, 0.0));           // tam üstünde: d² = 0 ≤ 0

    kontrol::baslik("Öklid yanıltır: hızlı hedef sağa gidiyor");
    Eigen::Matrix2d Sh;
    Sh << 36, 0,
          0, 1;  // yatayda σ = 6 px, dikeyde σ = 1 px
    const std::vector<V> olcumler = {
        V(100, 54),   // 0: Öklid 4  → d² = 16   (kapı dışı!)
        V(112, 51),   // 1: Öklid ≈ 12.04 → d² = 4 + 1 = 5
        V(91, 50),    // 2: Öklid 9  → d² = 81/36 = 2.25
    };
    KONTROL_ESIT(2, en_iyi_olcum(olcumler, tahmin, Sh));
    KONTROL_ESIT(1, en_iyi_olcum({V(100, 54), V(112, 51)}, tahmin, Sh));   // Öklid'e en yakın olan elendi
    KONTROL_ESIT(-1, en_iyi_olcum({V(100, 54), V(100, 46)}, tahmin, Sh));  // hiçbiri kapıda değil
    KONTROL_ESIT(-1, en_iyi_olcum({}, tahmin, Sh));

    return kontrol::sonuc();
}
