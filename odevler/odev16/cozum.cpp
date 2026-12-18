#include "cozum.hpp"

#include <limits>

// (void)... satırlarını kendi kodunu yazınca sil.

double mahalanobis2(const Eigen::Vector2d& y, const Eigen::Matrix2d& S) {
    (void)y;
    (void)S;
    // TODO
    return 0.0;
}

bool kapida_mi(const Eigen::Vector2d& z, const Eigen::Vector2d& tahmin, const Eigen::Matrix2d& S,
               double esik) {
    (void)z;
    (void)tahmin;
    (void)S;
    (void)esik;
    // TODO
    return false;
}

int en_iyi_olcum(const std::vector<Eigen::Vector2d>& olcumler, const Eigen::Vector2d& tahmin,
                 const Eigen::Matrix2d& S, double esik) {
    (void)olcumler;
    (void)tahmin;
    (void)S;
    (void)esik;
    // TODO
    return -2;
}
