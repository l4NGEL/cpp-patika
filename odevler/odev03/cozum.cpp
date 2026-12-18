
#include "cozum.hpp"
#include <algorithm>

// 1. Kutunun alanı
double alan(const Kutu& k) {
    if (k.w <= 0.0 || k.h <= 0.0) {
        return 0.0;
    }

    return k.w * k.h;
}

// 2. İki kutunun kesişim alanı
double kesisim_alani(const Kutu& a, const Kutu& b) {
    if (a.w <= 0.0 || a.h <= 0.0 ||
        b.w <= 0.0 || b.h <= 0.0) {
        return 0.0;
    }

    double left = std::max(a.x, b.x);
    double upper = std::max(a.y, b.y);

    double right = std::min(a.x + a.w, b.x + b.w);
    double under = std::min(a.y + a.h, b.y + b.h);

    double width = std::max(0.0, right - left);
    double height = std::max(0.0, under - upper);

    return width * height;
}

// 3. IoU
double iou(const Kutu& a, const Kutu& b) {
    double kes = kesisim_alani(a, b);

    double birlesim = alan(a) + alan(b) - kes;

    if (birlesim <= 0.0) {
        return 0.0;
    }

    return kes / birlesim;
}

// 4. Kutunun yatay merkezi
double merkez_x(const Kutu& k) {
    return k.x + k.w / 2.0;
}

// 5. Kutunun dikey merkezi
double merkez_y(const Kutu& k) {
    return k.y + k.h / 2.0;
}
