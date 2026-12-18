#pragma once

#include <vector>

#include <Eigen/Dense>

// 2B ölçüm için ki-kare eşikleri (2 serbestlik derecesi)
constexpr double KAPI_99 = 9.21;
constexpr double KAPI_95 = 5.99;

// d² = yᵀ S⁻¹ y. S simetrik pozitif tanımlı. inverse() KULLANMA: ldlt().
double mahalanobis2(const Eigen::Vector2d& y, const Eigen::Matrix2d& S);

// z ölçümü, tahmin edilen konum ve S ile kapının içinde mi? (d² <= esik)
bool kapida_mi(const Eigen::Vector2d& z, const Eigen::Vector2d& tahmin, const Eigen::Matrix2d& S,
               double esik = KAPI_99);

// Kapının içindeki ölçümlerden d²'si en küçük olanın indeksi. Kapıda ölçüm yoksa -1.
int en_iyi_olcum(const std::vector<Eigen::Vector2d>& olcumler, const Eigen::Vector2d& tahmin,
                 const Eigen::Matrix2d& S, double esik = KAPI_99);
