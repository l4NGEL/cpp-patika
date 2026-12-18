#pragma once

#include <vector>

#include "tespit.hpp"

// Sınıf bazlı açgözlü (greedy) NMS:
//  - En yüksek güvenliden başla, onu tut.
//  - AYNI sınıftan ve TUTULAN bir kutuyla IoU'su iou_esigi'nden KESİN büyük olan her tespiti bastır.
//  - Farklı sınıflar birbirini bastırmaz.
// Çıktı güvene göre azalan sırada (eşit güvende orijinal sıra korunur).
std::vector<Tespit> nms(std::vector<Tespit> tespitler, double iou_esigi);
