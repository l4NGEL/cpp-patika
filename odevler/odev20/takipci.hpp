#pragma once
// Ödev 19'daki mini takipçinin çalışan hâli. Bu dosyaya dokunma.
// (Ödev 19'u bitirmeden okuma!)

#include <algorithm>
#include <cstddef>
#include <vector>

#include "kutu.hpp"
#include "takip_ortak.hpp"

struct TakipAyari {
    double min_iou = 0.3;
    int onay_isabet = 3;
    int max_kayip = 5;
};

struct IzCikti {
    int id;
    Kutu kutu;
};

class Takipci {
public:
    explicit Takipci(TakipAyari ayar = {}) : ayar_(ayar) {}

    std::vector<IzCikti> adim(const std::vector<Kutu>& tespitler) {
        std::vector<Kutu> tahminler;
        for (IzKaydi& iz : izler_) {
            iz.filtre.tahmin();
            tahminler.push_back(iz.filtre.kutu());
        }
        const Eslestirme e = eslestir(tahminler, tespitler, ayar_.min_iou);
        for (const auto& [i, j] : e.ciftler) {
            izler_[i].filtre.guncelle(tespitler[j]);
            ++izler_[i].isabet;
            izler_[i].kayip = 0;
        }
        for (int i : e.esiz_izler) ++izler_[i].kayip;
        const TakipAyari a = ayar_;
        izler_.erase(std::remove_if(izler_.begin(), izler_.end(), [a](const IzKaydi& iz) {
                         return (iz.isabet < a.onay_isabet && iz.kayip > 0) || iz.kayip > a.max_kayip;
                     }),
                     izler_.end());
        for (int j : e.esiz_tespitler) izler_.push_back({sonraki_id_++, KutuFiltresi(tespitler[j]), 1, 0});
        std::vector<IzCikti> cikti;
        for (const IzKaydi& iz : izler_)
            if (iz.isabet >= ayar_.onay_isabet && iz.kayip == 0) cikti.push_back({iz.id, iz.filtre.kutu()});
        std::sort(cikti.begin(), cikti.end(), [](const IzCikti& x, const IzCikti& y) { return x.id < y.id; });
        return cikti;
    }

    std::size_t iz_sayisi() const { return izler_.size(); }

private:
    struct IzKaydi {
        int id;
        KutuFiltresi filtre;
        int isabet;
        int kayip;
    };
    TakipAyari ayar_;
    std::vector<IzKaydi> izler_;
    int sonraki_id_ = 1;
};
