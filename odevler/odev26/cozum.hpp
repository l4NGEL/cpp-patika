#pragma once

#include <opencv2/core.hpp>

#include "goruntu.hpp"

// genislik × yukseklik, siyah (0) gri görüntü; r dikdörtgeninin içini `deger` ile doldur.
// at<uchar>(y, x) ile, iki döngüyle yaz (cv::rectangle kullanma). r görüntüden taşarsa taşan kısmı atla.
cv::Mat dikdortgen_ciz(int genislik, int yukseklik, cv::Rect r, uchar deger);

// Gri (CV_8UC1) görüntünün ortalama parlaklığı. Satır işaretçisiyle (m.ptr<uchar>(y)) dolaş.
// Tür CV_8UC1 değilse ya da görüntü boşsa std::invalid_argument.
double ortalama_parlaklik(const cv::Mat& gri);

// Her piksele k ekle (255'te doyur: cv::saturate_cast<uchar>). Girdiyi DEĞİŞTİRME, yeni görüntü döndür.
cv::Mat parlat(const cv::Mat& gri, int k);

// BGR (CV_8UC3) → gri, elle: gri = 0.299 R + 0.587 G + 0.114 B (en yakın tamsayıya yuvarla).
// Dikkat: OpenCV'de kanal sırası B, G, R.
cv::Mat griye_cevir(const cv::Mat& bgr);

// Goruntu → cv::Mat: bağımsız (derin) kopya. Dönen Mat, g yok olduktan sonra da geçerli olmalı.
cv::Mat goruntuden_mat(const Goruntu& g);
// cv::Mat (CV_8UC1) → Goruntu. Mat sürekli olmayabilir (bir ROI ise): satır satır kopyala.
Goruntu mattan_goruntu(const cv::Mat& m);
