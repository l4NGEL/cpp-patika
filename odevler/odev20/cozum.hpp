#pragma once

#include <vector>

#include "kutu.hpp"
#include "takipci.hpp"

// Bir karede: gerçek (ground truth) nesne `gt`, takipçinin `iz` kimliğiyle eşleşti.
struct KareEslesme {
    int gt;
    int iz;
};

// ID değişimi (IDSW): bir gt nesnesinin eşleştiği iz kimliği, en son eşleştiği kimlikten farklıysa +1.
// Eşleşmediği kareler (o karede yok) sayımı bozmaz: 1, -, 1 → 0 değişim; 1, -, 2 → 1 değişim.
int id_degisimi(const std::vector<std::vector<KareEslesme>>& kareler);

// MOTA = 1 − (FN + FP + IDSW) / GT. gt_toplam <= 0 ise std::invalid_argument.
double mota(int fn, int fp, int idsw, int gt_toplam);

struct GtNesne {
    int id;
    Kutu kutu;
};

struct Kare {
    std::vector<GtNesne> gt;      // bu karede gerçekte olan nesneler
    std::vector<Kutu> tespitler;  // dedektörün bu karede verdiği kutular
};

struct Metrikler {
    int tp = 0, fn = 0, fp = 0, idsw = 0, gt_toplam = 0;
    double mota = 0;
};

// Takipciyi `ayar` ile sahnede koştur. Her karede gt kutularını takipçi çıktısıyla eslestir(...,
// eslesme_iou) ile eşle: eşleşen = TP, eşleşmeyen gt = FN, eşleşmeyen çıktı = FP.
// Eşleşmelerden IDSW'yi, sonra MOTA'yı hesapla.
Metrikler degerlendir(const std::vector<Kare>& sahne, TakipAyari ayar, double eslesme_iou = 0.5);
