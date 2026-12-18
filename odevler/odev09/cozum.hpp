#pragma once

#include <cstddef>
#include <vector>

#include "tespit.hpp"

// Güvene göre BÜYÜKTEN küçüğe sıralar. Güveni eşit olanların kendi aralarındaki sırası korunur.
void guvene_gore_sirala(std::vector<Tespit>& t);

// Güveni esik'ten KÜÇÜK olanları siler (eşit olan kalır). Kalanların sırası korunur.
void dusuk_guveni_ele(std::vector<Tespit>& t, double esik);

// Verilen sınıftan kaç tespit var?
int sinif_say(const std::vector<Tespit>& t, int sinif);

// En yüksek güvenli n tespit, güvene göre azalan sırada. n > boyut ise hepsi.
std::vector<Tespit> en_iyi_n(std::vector<Tespit> t, std::size_t n);

// Güvenlerin ortalaması; boşsa 0.
double ortalama_guven(const std::vector<Tespit>& t);
