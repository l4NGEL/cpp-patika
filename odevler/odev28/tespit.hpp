#pragma once
// Ödev 27'nin çalışan hâli (arka plan farkı → kutular). Bu dosyaya dokunma.
// (Ödev 27'yi bitirmeden okuma!)

#include <algorithm>
#include <stdexcept>
#include <vector>

#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>

namespace tespit {

inline cv::Mat on_plan_maskesi(const cv::Mat& kare, const cv::Mat& arka, int esik, int acma = 3) {
    if (kare.size() != arka.size() || kare.type() != CV_8UC1 || arka.type() != CV_8UC1)
        throw std::invalid_argument("boyut/tür");
    cv::Mat fark, maske;
    cv::absdiff(kare, arka, fark);
    cv::threshold(fark, maske, esik, 255, cv::THRESH_BINARY);
    if (acma > 1)
        cv::morphologyEx(maske, maske, cv::MORPH_OPEN, cv::getStructuringElement(cv::MORPH_RECT, {acma, acma}));
    return maske;
}

inline std::vector<cv::Rect> kutulari_bul(const cv::Mat& maske, int min_alan) {
    std::vector<std::vector<cv::Point>> konturlar;
    cv::findContours(maske.clone(), konturlar, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
    std::vector<cv::Rect> kutular;
    for (const auto& k : konturlar) {
        const cv::Rect r = cv::boundingRect(k);
        if (r.area() >= min_alan) kutular.push_back(r);
    }
    std::sort(kutular.begin(), kutular.end(),
              [](const cv::Rect& a, const cv::Rect& b) { return a.x != b.x ? a.x < b.x : a.y < b.y; });
    return kutular;
}

}  // namespace tespit
