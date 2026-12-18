#include "cozum.hpp"

#include <algorithm>
#include <stdexcept>

#include <opencv2/imgproc.hpp>

// (void)... satırlarını kendi kodunu yazınca sil.

cv::Mat on_plan_maskesi(const cv::Mat& kare, const cv::Mat& arka, int esik, int acma) {
    (void)kare;
    (void)arka;
    (void)esik;
    (void)acma;
    // TODO: cv::absdiff → cv::threshold(..., cv::THRESH_BINARY) → cv::morphologyEx(..., cv::MORPH_OPEN, çekirdek)
    return cv::Mat();
}

std::vector<cv::Rect> kutulari_bul(const cv::Mat& maske, int min_alan) {
    (void)maske;
    (void)min_alan;
    // TODO: cv::findContours(..., cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE) → cv::boundingRect
    return {};
}

void arka_plani_guncelle(cv::Mat& arka_f32, const cv::Mat& kare, double alfa) {
    (void)arka_f32;
    (void)kare;
    (void)alfa;
    // TODO: boşsa kare.convertTo(arka_f32, CV_32F); değilse cv::accumulateWeighted(kare, arka_f32, alfa)
}
