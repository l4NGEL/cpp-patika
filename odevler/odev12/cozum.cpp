#include "cozum.hpp"

#include <cmath>

// Kodun çoğu bugün cozum.hpp'de (şablonlar başlıkta olmalı). Burada yalnız şablon olmayan fonksiyon var.

Mat<2, 2> donme(double aci_rad) {
    (void)aci_rad;
    Mat<2, 2> d{};
    // TODO: [[cos, -sin], [sin, cos]]
    return d;
}
