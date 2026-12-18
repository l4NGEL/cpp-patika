#include "cozum.hpp"

#include <stdexcept>

// (void)... satırlarını kendi kodunu yazınca sil.

Eigen::Matrix4d sabit_hiz_F(double dt) {
    (void)dt;
    // TODO
    return Eigen::Matrix4d::Zero();
}

Eigen::Matrix2d ornek_kovaryans(const std::vector<Eigen::Vector2d>& noktalar) {
    (void)noktalar;
    // TODO
    return Eigen::Matrix2d::Zero();
}

Eigen::Vector2d coz_spd(const Eigen::Matrix2d& A, const Eigen::Vector2d& b) {
    (void)A;
    (void)b;
    // TODO
    return Eigen::Vector2d::Zero();
}

Eigen::MatrixXd satir_merkezle(Eigen::MatrixXd M) {
    // TODO
    return M;
}
