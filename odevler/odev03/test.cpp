#include "cozum.hpp"
#include "kontrol.hpp"

int main() {
    const double e = 1e-9;

    kontrol::baslik("alan");
    KONTROL_YAKIN(1200.0, alan({10, 20, 30, 40}), e);
    KONTROL_YAKIN(0.0, alan({0, 0, -5, 10}), e);
    KONTROL_YAKIN(0.0, alan({0, 0, -5, -10}), e);  // negatif x negatif tuzağı

    kontrol::baslik("merkez");
    KONTROL_YAKIN(25.0, merkez_x({10, 20, 30, 40}), e);
    KONTROL_YAKIN(40.0, merkez_y({10, 20, 30, 40}), e);

    kontrol::baslik("kesisim_alani");
    const Kutu a{0, 0, 10, 10};
    KONTROL_YAKIN(100.0, kesisim_alani(a, a), e);                // kendisiyle
    KONTROL_YAKIN(25.0, kesisim_alani(a, {5, 5, 10, 10}), e);    // çeyrek örtüşme
    KONTROL_YAKIN(25.0, kesisim_alani({5, 5, 10, 10}, a), e);    // sıra önemli değil
    KONTROL_YAKIN(0.0, kesisim_alani(a, {10, 0, 10, 10}), e);    // yalnız kenarda değiyor
    KONTROL_YAKIN(0.0, kesisim_alani(a, {20, 20, 5, 5}), e);     // uzak: negatif x negatif tuzağı
    KONTROL_YAKIN(4.0, kesisim_alani(a, {3, 3, 2, 2}), e);       // biri ötekinin içinde

    kontrol::baslik("iou");
    KONTROL_YAKIN(1.0, iou(a, a), e);
    KONTROL_YAKIN(25.0 / 175.0, iou(a, {5, 5, 10, 10}), e);
    KONTROL_YAKIN(0.0, iou(a, {20, 20, 5, 5}), e);
    KONTROL_YAKIN(0.04, iou(a, {3, 3, 2, 2}), e);
    KONTROL_YAKIN(0.0, iou({0, 0, 0, 0}, {0, 0, 0, 0}), e);  // sıfıra bölme yok
    // 8 px'lik hedef 4 px kaydı: IoU ne kadar düşüyor, gör
    KONTROL_YAKIN(1.0 / 3.0, iou({0, 0, 8, 8}, {4, 0, 8, 8}), e);

    return kontrol::sonuc();
}
