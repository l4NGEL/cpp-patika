#pragma once
// Takip ödevlerinin ortak kutusu. Sol üst köşe (x, y), genişlik w, yükseklik h.
// Bu dosya hazır; dokunma.

#include <algorithm>

struct Kutu {
    double x = 0, y = 0, w = 0, h = 0;
    double cx() const { return x + w / 2; }
    double cy() const { return y + h / 2; }
};

// Merkezden kutu kur.
inline Kutu merkezden(double cx, double cy, double w, double h) { return {cx - w / 2, cy - h / 2, w, h}; }

// Ödev 03'teki IoU'nun çalışan hâli.
inline double iou(const Kutu& a, const Kutu& b) {
    const double iw = std::min(a.x + a.w, b.x + b.w) - std::max(a.x, b.x);
    const double ih = std::min(a.y + a.h, b.y + b.h) - std::max(a.y, b.y);
    const double kesisim = std::max(0.0, iw) * std::max(0.0, ih);
    const double birlesim = a.w * a.h + b.w * b.h - kesisim;
    return birlesim <= 0.0 ? 0.0 : kesisim / birlesim;
}
