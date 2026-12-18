#pragma once
// Mini takipçinin hazır parçaları. Bu dosyaya dokunma.
//  - KutuFiltresi: kutu merkezini sabit hızla tahmin eden küçük filtre (alfa-beta)
//  - eslestir:     Ödev 18'deki açgözlü eşleştirmenin çalışan hâli

#include <algorithm>
#include <utility>
#include <vector>

#include "kutu.hpp"

// Alfa-beta filtresi: kararlı duruma oturmuş sabit hız Kalman'ının basitleştirilmiş hâli.
// K'yı her adım hesaplamak yerine sabit iki kazanç kullanır: alfa (konum) ve beta (hız).
class KutuFiltresi {
public:
    explicit KutuFiltresi(const Kutu& k, double alfa = 0.6, double beta = 0.3)
        : cx_(k.cx()), cy_(k.cy()), w_(k.w), h_(k.h), alfa_(alfa), beta_(beta) {}

    // Bir kare ilerle: merkez += hız. (Kalman'daki x = F x)
    void tahmin() {
        cx_ += vx_;
        cy_ += vy_;
    }

    // Tespitle düzelt. r: yenilik (ölçüm - tahmin). (Kalman'daki x += K y)
    void guncelle(const Kutu& z) {
        const double rx = z.cx() - cx_, ry = z.cy() - cy_;
        cx_ += alfa_ * rx;
        cy_ += alfa_ * ry;
        vx_ += beta_ * rx;
        vy_ += beta_ * ry;
        w_ += alfa_ * (z.w - w_);
        h_ += alfa_ * (z.h - h_);
    }

    Kutu kutu() const { return merkezden(cx_, cy_, w_, h_); }
    double vx() const { return vx_; }
    double vy() const { return vy_; }

private:
    double cx_, cy_, w_, h_;
    double vx_ = 0, vy_ = 0;
    double alfa_, beta_;
};

struct Eslestirme {
    std::vector<std::pair<int, int>> ciftler;   // (iz indeksi, tespit indeksi), iz indeksine göre sıralı
    std::vector<int> esiz_izler;
    std::vector<int> esiz_tespitler;
};

// Global açgözlü IoU eşleştirmesi (Ödev 18).
inline Eslestirme eslestir(const std::vector<Kutu>& izler, const std::vector<Kutu>& tespitler, double min_iou) {
    struct Aday { double deger; int i, j; };
    std::vector<Aday> adaylar;
    for (int i = 0; i < static_cast<int>(izler.size()); ++i)
        for (int j = 0; j < static_cast<int>(tespitler.size()); ++j) {
            const double d = iou(izler[i], tespitler[j]);
            if (d >= min_iou) adaylar.push_back({d, i, j});
        }
    std::stable_sort(adaylar.begin(), adaylar.end(), [](const Aday& a, const Aday& b) { return a.deger > b.deger; });
    std::vector<bool> iz_dolu(izler.size(), false), te_dolu(tespitler.size(), false);
    Eslestirme e;
    for (const Aday& a : adaylar) {
        if (iz_dolu[a.i] || te_dolu[a.j]) continue;
        iz_dolu[a.i] = te_dolu[a.j] = true;
        e.ciftler.push_back({a.i, a.j});
    }
    std::sort(e.ciftler.begin(), e.ciftler.end());
    for (int i = 0; i < static_cast<int>(izler.size()); ++i)
        if (!iz_dolu[i]) e.esiz_izler.push_back(i);
    for (int j = 0; j < static_cast<int>(tespitler.size()); ++j)
        if (!te_dolu[j]) e.esiz_tespitler.push_back(j);
    return e;
}
