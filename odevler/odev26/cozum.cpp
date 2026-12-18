#include "cozum.hpp"

#include <stdexcept>

// (void)... satırlarını kendi kodunu yazınca sil.

cv::Mat dikdortgen_ciz(int genislik, int yukseklik, cv::Rect r, uchar deger) {
    (void)genislik;
    (void)yukseklik;
    (void)r;
    (void)deger;
    // TODO: cv::Mat::zeros(yukseklik, genislik, CV_8UC1) — dikkat: önce SATIR (yükseklik)
    return cv::Mat();
}

double ortalama_parlaklik(const cv::Mat& gri) {
    (void)gri;
    // TODO
    return -1.0;
}

cv::Mat parlat(const cv::Mat& gri, int k) {
    (void)gri;
    (void)k;
    // TODO: önce clone()
    return cv::Mat();
}

cv::Mat griye_cevir(const cv::Mat& bgr) {
    (void)bgr;
    // TODO: at<cv::Vec3b>(y, x)[0] mavi, [1] yeşil, [2] kırmızı
    return cv::Mat();
}

cv::Mat goruntuden_mat(const Goruntu& g) {
    (void)g;
    // TODO
    return cv::Mat();
}

Goruntu mattan_goruntu(const cv::Mat& m) {
    (void)m;
    // TODO
    return Goruntu(1, 1);
}
