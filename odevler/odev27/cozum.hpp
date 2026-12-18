#pragma once

#include <vector>

#include <opencv2/core.hpp>

// Hareketli nesne maskesi: |kare − arka| > esik olan pikseller 255, diğerleri 0.
// Sonra `acma` × `acma` dikdörtgen çekirdekle morfolojik AÇMA (erozyon + genleşme): tek tük gürültü
// pikseli silinir, büyük nesneler yerinde kalır. acma <= 1 ise açma yapma.
// kare ve arka: aynı boyutta CV_8UC1. Değilse std::invalid_argument.
cv::Mat on_plan_maskesi(const cv::Mat& kare, const cv::Mat& arka, int esik, int acma = 3);

// Maskede dış konturları bul, her birini sınırlayıcı kutuya çevir, alanı (w*h) min_alan'dan
// küçük olanları at. Sonucu önce x'e, eşitse y'ye göre sırala.
std::vector<cv::Rect> kutulari_bul(const cv::Mat& maske, int min_alan);

// Yavaş değişen ışığa uyum: arka = (1 − alfa) · arka + alfa · kare.
// arka_f32 CV_32FC1 (birikim için ondalık). Boşsa kare'nin ondalık kopyasıyla başlat.
void arka_plani_guncelle(cv::Mat& arka_f32, const cv::Mat& kare, double alfa);
