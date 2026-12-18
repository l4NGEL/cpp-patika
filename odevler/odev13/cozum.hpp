#pragma once

#include <vector>

#include <Eigen/Dense>

// Durum [x, y, vx, vy] için sabit hız geçiş matrisi:
//   x'  = x + vx*dt      vx' = vx
//   y'  = y + vy*dt      vy' = vy
Eigen::Matrix4d sabit_hiz_F(double dt);

// 2B noktaların örnek kovaryansı: Σ (p - m)(p - m)ᵀ / (n - 1).
// n < 2 ise std::invalid_argument.
Eigen::Matrix2d ornek_kovaryans(const std::vector<Eigen::Vector2d>& noktalar);

// A x = b'yi çöz. A simetrik pozitif tanımlı (ör. bir kovaryans). inverse() KULLANMA: ldlt().
Eigen::Vector2d coz_spd(const Eigen::Matrix2d& A, const Eigen::Vector2d& b);

// Her satırdan o satırın ortalamasını çıkar. Boyut çalışırken belli (MatrixXd).
Eigen::MatrixXd satir_merkezle(Eigen::MatrixXd M);
