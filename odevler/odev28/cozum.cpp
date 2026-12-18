#include "cozum.hpp"

#include <chrono>

#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>

// (void)... satırlarını kendi kodunu yazınca sil.

Kutu rect_to_kutu(const cv::Rect& r) {
    (void)r;
    // TODO
    return Kutu{0, 0, 0, 0};
}

cv::Rect kutu_to_rect(const Kutu& k) {
    (void)k;
    // TODO
    return cv::Rect();
}

Hat::Hat(cv::Mat arka_plan, TakipAyari ayar, int esik, int min_alan)
    : arka_(arka_plan), takipci_(ayar), esik_(esik), min_alan_(min_alan) {}

std::vector<IzCikti> Hat::isle(const cv::Mat& gri_kare) {
    (void)gri_kare;
    // TODO:
    // 1) zamanlayıcıyı başlat; tespit::on_plan_maskesi + tespit::kutulari_bul; süreyi sure_.tespit_ms'ye ekle
    // 2) cv::Rect'leri Kutu'ya çevir; takipci_.adim(...); süreyi sure_.takip_ms'ye ekle
    // 3) ++sure_.kare
    return {};
}

void Hat::ciz(cv::Mat& bgr, const std::vector<IzCikti>& izler) {
    (void)bgr;
    (void)izler;
    // TODO: cv::rectangle ve cv::putText
}

int video_kare_say(const std::string& yol) {
    (void)yol;
    // TODO: cv::VideoCapture cap(yol); açılmadıysa -1; while (cap.read(kare)) ++n;
    return -2;
}
