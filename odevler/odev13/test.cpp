#include <stdexcept>

#include "cozum.hpp"
#include "kontrol.hpp"

template <typename Hata, typename F>
bool firlatir_mi(F f) {
    try {
        f();
    } catch (const Hata&) {
        return true;
    } catch (...) {
        return false;
    }
    return false;
}

int main() {
    kontrol::baslik("sabit hız F");
    const Eigen::Matrix4d F = sabit_hiz_F(0.5);
    Eigen::Matrix4d beklenen;
    beklenen << 1, 0, 0.5, 0,
                0, 1, 0, 0.5,
                0, 0, 1, 0,
                0, 0, 0, 1;
    KONTROL(F.isApprox(beklenen));
    // (2, 3) konumunda, (4, -2) hızla giden hedef 0.5 s sonra (4, 2)'de
    const Eigen::Vector4d x0(2, 3, 4, -2);
    KONTROL((F * x0).isApprox(Eigen::Vector4d(4, 2, 4, -2)));
    KONTROL((sabit_hiz_F(0.0)).isApprox(Eigen::Matrix4d::Identity()));

    kontrol::baslik("örnek kovaryans");
    // x ile y birlikte artıyor → pozitif ilişki
    const std::vector<Eigen::Vector2d> noktalar = {{1, 2}, {2, 4}, {3, 6}, {4, 8}};
    const Eigen::Matrix2d C = ornek_kovaryans(noktalar);
    Eigen::Matrix2d C_beklenen;
    C_beklenen << 5.0 / 3.0, 10.0 / 3.0,
                  10.0 / 3.0, 20.0 / 3.0;
    KONTROL(C.isApprox(C_beklenen));
    KONTROL(C.isApprox(C.transpose()));  // kovaryans simetriktir
    KONTROL(firlatir_mi<std::invalid_argument>([] { (void)ornek_kovaryans(std::vector<Eigen::Vector2d>{Eigen::Vector2d(1, 1)}); }));

    kontrol::baslik("ldlt ile çözme");
    Eigen::Matrix2d A;
    A << 4, 1,
         1, 3;
    const Eigen::Vector2d b(1, 2);
    const Eigen::Vector2d x = coz_spd(A, b);
    KONTROL((A * x).isApprox(b));
    KONTROL(x.isApprox(Eigen::Vector2d(1.0 / 11.0, 7.0 / 11.0)));

    kontrol::baslik("dinamik boyut: satır merkezleme");
    Eigen::MatrixXd M(2, 3);
    M << 1, 2, 3,
         10, 20, 60;
    const Eigen::MatrixXd Mm = satir_merkezle(M);
    KONTROL_ESIT(2, static_cast<int>(Mm.rows()));
    KONTROL_ESIT(3, static_cast<int>(Mm.cols()));
    Eigen::MatrixXd Mm_beklenen(2, 3);
    Mm_beklenen << -1, 0, 1,
                   -20, -10, 30;
    KONTROL(Mm.isApprox(Mm_beklenen));
    KONTROL_YAKIN(0.0, Mm.rowwise().sum().norm(), 1e-12);

    return kontrol::sonuc();
}
