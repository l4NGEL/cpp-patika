#pragma once

#include <Eigen/Dense>

// 2B sabit hız Kalman filtresi. Durum x = [x, y, vx, vy]ᵀ, ölçüm z = [x, y]ᵀ.
class SabitHizKalman {
public:
    using Durum = Eigen::Vector4d;            // 4×1
    using Olcum = Eigen::Vector2d;            // 2×1
    using Kazanc = Eigen::Matrix<double, 4, 2>;

    // dt: adım süresi (s). ivme_sigma: beklenmedik ivmenin standart sapması (σₐ).
    // olcum_sigma: konum ölçümünün standart sapması (σ).
    SabitHizKalman(double dt, double ivme_sigma, double olcum_sigma);

    // İlk ölçümle başlat: x = [zₓ, zᵧ, 0, 0], P = köşegen(σ², σ², hiz_sigma², hiz_sigma²).
    void baslat(const Olcum& z, double hiz_sigma = 100.0);

    void tahmin();                  // x = F x,  P = F P Fᵀ + Q
    void guncelle(const Olcum& z);  // y, S, K, x, P (Joseph formu). K'yı son_K_'ya yaz.

    // Okuma kapıları (hazır)
    const Durum& x() const { return x_; }
    const Eigen::Matrix4d& P() const { return P_; }
    const Eigen::Matrix4d& F() const { return F_; }
    const Eigen::Matrix4d& Q() const { return Q_; }
    const Eigen::Matrix<double, 2, 4>& H() const { return H_; }
    const Eigen::Matrix2d& R() const { return R_; }
    const Kazanc& son_K() const { return son_K_; }

private:
    Durum x_ = Durum::Zero();
    Eigen::Matrix4d P_ = Eigen::Matrix4d::Zero();
    Eigen::Matrix4d F_ = Eigen::Matrix4d::Zero();
    Eigen::Matrix4d Q_ = Eigen::Matrix4d::Zero();
    Eigen::Matrix<double, 2, 4> H_ = Eigen::Matrix<double, 2, 4>::Zero();
    Eigen::Matrix2d R_ = Eigen::Matrix2d::Zero();
    Kazanc son_K_ = Kazanc::Zero();
};
