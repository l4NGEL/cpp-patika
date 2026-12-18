#pragma once

#include <cstddef>
#include <vector>

#include "kutu.hpp"
#include "takip_ortak.hpp"

struct TakipAyari {
    double min_iou = 0.3;   // tahmin ile tespit en az bu kadar örtüşmeli
    int onay_isabet = 3;    // iz kaç isabetten sonra ekrana çıkar
    int max_kayip = 5;      // onaylı iz en fazla kaç kare tespitsiz yaşar
};

struct IzCikti {
    int id;
    Kutu kutu;
};

class Takipci {
public:
    explicit Takipci(TakipAyari ayar = {}) : ayar_(ayar) {}

    // Bir karenin tespitlerini işler, ekrana çıkacak izleri döndürür (id'ye göre sıralı). Adımlar:
    //  1. Her izin filtresiyle tahmin()
    //  2. Tahmini kutularla tespitleri eslestir(..., ayar_.min_iou)
    //  3. Eşleşen iz: guncelle(tespit), isabet++, kayip = 0
    //  4. Eşleşmeyen iz: kayip++
    //  5. Sil: (isabet < onay_isabet ve kayip > 0)  ya da  (kayip > max_kayip)
    //  6. Eşleşmeyen tespit: yeni iz (id = sonraki_id_++, isabet = 1, kayip = 0)
    //  7. Çıktı: isabet >= onay_isabet ve kayip == 0 olan izler → {id, filtre.kutu()}
    std::vector<IzCikti> adim(const std::vector<Kutu>& tespitler);

    std::size_t iz_sayisi() const { return izler_.size(); }   // hazır (silinmemiş bütün izler)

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
