#pragma once
// Bir dedektör çıktısı. Kutu: sol üst köşe (x, y), genişlik w, yükseklik h.
// Bu dosya hazır; dokunma.

#include <algorithm>

struct Tespit {
    double x, y, w, h;
    double guven;  // 0..1
    int sinif;     // 0: drone, 1: kuş, ...
};

// Ödev 03'teki IoU'nun çalışan hâli.
inline double iou(const Tespit& a, const Tespit& b) {
    const double iw = std::min(a.x + a.w, b.x + b.w) - std::max(a.x, b.x);
    const double ih = std::min(a.y + a.h, b.y + b.h) - std::max(a.y, b.y);
    const double kesisim = std::max(0.0, iw) * std::max(0.0, ih);
    const double birlesim = std::max(0.0, a.w) * std::max(0.0, a.h) +
                            std::max(0.0, b.w) * std::max(0.0, b.h) - kesisim;
    return birlesim <= 0.0 ? 0.0 : kesisim / birlesim;
}
