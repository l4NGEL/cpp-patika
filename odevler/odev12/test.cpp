#include <cmath>
#include <type_traits>
#include <utility>

#include "cozum.hpp"
#include "kontrol.hpp"

// Derleme zamanı sorusu: A * B ifadesi derlenebiliyor mu?
template <class A, class B, class = void>
struct carpilabilir : std::false_type {};
template <class A, class B>
struct carpilabilir<A, B, std::void_t<decltype(std::declval<A>() * std::declval<B>())>> : std::true_type {};

template <int R, int C>
bool esit(const Mat<R, C>& a, const Mat<R, C>& b, double tol = 1e-12) {
    for (int i = 0; i < R * C; ++i)
        if (std::fabs(a.v[i] - b.v[i]) > tol) return false;
    return true;
}

int main() {
    kontrol::baslik("boyut türün parçası");
    KONTROL(sizeof(Mat<3, 3>) == 9 * sizeof(double));  // öbek yok, veri nesnenin içinde
    KONTROL((carpilabilir<Mat<2, 3>, Mat<3, 4>>::value));
    KONTROL((!carpilabilir<Mat<2, 3>, Mat<2, 3>>::value));  // iç boyut tutmuyor: derlenmez
    KONTROL((!carpilabilir<Mat<4, 4>, Mat<2, 4>>::value));
    KONTROL((std::is_same_v<decltype(Mat<4, 2>{} * Mat<2, 4>{}), Mat<4, 4>>));

    kontrol::baslik("birim ve transpoz");
    const Mat<3, 3> I = Mat<3, 3>::birim();
    KONTROL(esit(I, Mat<3, 3>{{1, 0, 0, 0, 1, 0, 0, 0, 1}}));
    const Mat<2, 3> a{{1, 2, 3, 4, 5, 6}};
    const Mat<3, 2> at = a.transpoz();
    KONTROL(esit(at, Mat<3, 2>{{1, 4, 2, 5, 3, 6}}));

    kontrol::baslik("toplama ve çarpma");
    KONTROL(esit(a + a, Mat<2, 3>{{2, 4, 6, 8, 10, 12}}));
    const Mat<3, 2> b{{7, 8, 9, 10, 11, 12}};
    KONTROL(esit(a * b, Mat<2, 2>{{58, 64, 139, 154}}));
    KONTROL(esit(a * I, a));

    kontrol::baslik("Kalman boyutları: H·P·Hᵀ");
    // H: 4 durumdan (x, y, vx, vy) yalnız konumu ölçer → 2×4
    const Mat<2, 4> H{{1, 0, 0, 0,
                       0, 1, 0, 0}};
    Mat<4, 4> P = Mat<4, 4>::birim();
    P(0, 0) = 3;
    P(1, 1) = 5;
    const Mat<2, 2> S = H * P * H.transpoz();
    KONTROL(esit(S, Mat<2, 2>{{3, 0, 0, 5}}));

    kontrol::baslik("dönme matrisi");
    const double pi = 3.14159265358979323846;
    const Mat<2, 1> ex{{1, 0}};
    KONTROL(esit(donme(pi / 2) * ex, Mat<2, 1>{{0, 1}}, 1e-12));     // x ekseni 90° → y ekseni
    KONTROL(esit(donme(pi / 6) * donme(pi / 3), donme(pi / 2), 1e-12));  // 30° + 60° = 90°
    KONTROL(esit(donme(0.7) * donme(0.7).transpoz(), Mat<2, 2>::birim(), 1e-12));  // Rᵀ = R⁻¹

    return kontrol::sonuc();
}
