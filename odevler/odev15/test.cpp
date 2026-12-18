#include <cmath>

#include "cozum.hpp"
#include "kontrol.hpp"

// P simetrik mi ve köşegeni pozitif mi? (Sağlıklı bir kovaryansın en temel iki özelliği.)
bool saglikli(const Eigen::Matrix4d& P) {
    return (P - P.transpose()).norm() < 1e-9 && (P.diagonal().array() > 0).all();
}

int main() {
    kontrol::baslik("kurucu: F, H, R, Q");
    const SabitHizKalman k(0.1, 2.0, 0.5);
    Eigen::Matrix4d F;
    F << 1, 0, 0.1, 0,
         0, 1, 0, 0.1,
         0, 0, 1, 0,
         0, 0, 0, 1;
    KONTROL(k.F().isApprox(F));
    Eigen::Matrix<double, 2, 4> H;
    H << 1, 0, 0, 0,
         0, 1, 0, 0;
    KONTROL(k.H().isApprox(H));
    KONTROL(k.R().isApprox(Eigen::Matrix2d::Identity() * 0.25));
    // σₐ² = 4, dt = 0.1: dt⁴/4·4 = 0.0001, dt³/2·4 = 0.002, dt²·4 = 0.04
    KONTROL_YAKIN(0.0001, k.Q()(0, 0), 1e-12);
    KONTROL_YAKIN(0.002, k.Q()(0, 2), 1e-12);
    KONTROL_YAKIN(0.002, k.Q()(2, 0), 1e-12);
    KONTROL_YAKIN(0.04, k.Q()(2, 2), 1e-12);
    KONTROL_YAKIN(0.0001, k.Q()(1, 1), 1e-12);
    KONTROL_YAKIN(0.002, k.Q()(1, 3), 1e-12);
    KONTROL_YAKIN(0.0, k.Q()(0, 1), 1e-12);   // x ve y eksenleri bağımsız
    KONTROL_YAKIN(0.0, k.Q()(0, 3), 1e-12);

    kontrol::baslik("elle hesaplanmış bir adım (dt=1, σₐ=0, σ=1, hız σ=10)");
    SabitHizKalman e(1.0, 0.0, 1.0);
    e.baslat(SabitHizKalman::Olcum(0, 0), 10.0);
    KONTROL(e.x().isZero());
    KONTROL_YAKIN(1.0, e.P()(0, 0), 1e-12);
    KONTROL_YAKIN(100.0, e.P()(2, 2), 1e-12);
    e.tahmin();
    KONTROL_YAKIN(101.0, e.P()(0, 0), 1e-12);   // 1 + dt²·100
    KONTROL_YAKIN(100.0, e.P()(0, 2), 1e-12);   // konum–hız çapraz terimi doğdu
    KONTROL_YAKIN(100.0, e.P()(2, 2), 1e-12);
    e.guncelle(SabitHizKalman::Olcum(10.2, 0));
    KONTROL_YAKIN(101.0 / 102.0, e.son_K()(0, 0), 1e-12);
    KONTROL_YAKIN(100.0 / 102.0, e.son_K()(2, 0), 1e-12);   // konum hatası hıza geçiyor
    KONTROL_YAKIN(10.1, e.x()(0), 1e-12);
    KONTROL_YAKIN(10.0, e.x()(2), 1e-12);                    // hız ölçülmeden öğrenildi
    KONTROL_YAKIN(0.0, e.x()(1), 1e-12);
    KONTROL(saglikli(e.P()));

    kontrol::baslik("hızı öğrenmek: (3, -1) birim/s giden hedef");
    SabitHizKalman t(0.1, 0.5, 0.2);
    t.baslat(SabitHizKalman::Olcum(0, 0));
    double iz_once = 0, iz_sonra = 0;
    for (int i = 1; i <= 100; ++i) {
        t.tahmin();
        iz_once = t.P().trace();
        t.guncelle(SabitHizKalman::Olcum(0.3 * i, -0.1 * i));   // gürültüsüz ölçüm
        iz_sonra = t.P().trace();
    }
    KONTROL_YAKIN(3.0, t.x()(2), 0.05);
    KONTROL_YAKIN(-1.0, t.x()(3), 0.05);
    KONTROL(iz_sonra < iz_once);        // güncelleme belirsizliği azaltır
    KONTROL(saglikli(t.P()));

    kontrol::baslik("ölçüm gelmezse (örtülme): tahminle devam");
    const double x_son = t.x()(0);
    const double p00_son = t.P()(0, 0);
    for (int i = 0; i < 5; ++i) t.tahmin();   // 5 kare boyunca hedef görünmüyor
    KONTROL_YAKIN(x_son + 3.0 * 0.5, t.x()(0), 0.05);   // 0.5 s'de 1.5 birim ilerlemeli
    KONTROL(t.P()(0, 0) > p00_son);                        // ve belirsizlik büyümeli

    return kontrol::sonuc();
}
