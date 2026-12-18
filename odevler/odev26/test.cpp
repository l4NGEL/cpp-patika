#include <opencv2/imgproc.hpp>
#include <stdexcept>

#include "cozum.hpp"
#include "kontrol.hpp"

int main() {
    kontrol::baslik("Mat oluşturma ve at<uchar>(y, x)");
    const cv::Mat d = dikdortgen_ciz(8, 5, cv::Rect(2, 1, 3, 2), 200);   // x=2..4, y=1..2
    KONTROL(!d.empty());
    if (!d.empty()) {
        KONTROL_ESIT(5, d.rows);
        KONTROL_ESIT(8, d.cols);
        KONTROL(d.type() == CV_8UC1);
        KONTROL_ESIT(200, d.at<uchar>(1, 2));    // (y=1, x=2)
        KONTROL_ESIT(200, d.at<uchar>(2, 4));
        KONTROL_ESIT(0, d.at<uchar>(2, 5));
        KONTROL_ESIT(0, d.at<uchar>(3, 2));
        KONTROL_ESIT(6, cv::countNonZero(d));
    }
    const cv::Mat tas = dikdortgen_ciz(4, 4, cv::Rect(2, 2, 10, 10), 9);  // taşan dikdörtgen
    KONTROL(!tas.empty() && cv::countNonZero(tas) == 4);

    kontrol::baslik("ortalama parlaklık");
    KONTROL_YAKIN(200.0 * 6 / 40, ortalama_parlaklik(d), 1e-9);
    bool firladi = false;
    try { (void)ortalama_parlaklik(cv::Mat(2, 2, CV_8UC3)); } catch (const std::invalid_argument&) { firladi = true; }
    KONTROL(firladi);
    firladi = false;
    try { (void)ortalama_parlaklik(cv::Mat()); } catch (const std::invalid_argument&) { firladi = true; }
    KONTROL(firladi);

    kontrol::baslik("atama veriyi paylaşır, clone kopyalar");
    cv::Mat a = cv::Mat::zeros(3, 3, CV_8UC1);
    cv::Mat paylasan = a;            // yalnız başlık kopyalandı
    paylasan.at<uchar>(0, 0) = 77;
    KONTROL_ESIT(77, a.at<uchar>(0, 0));       // a da değişti!
    const cv::Mat p = parlat(a, 100);
    KONTROL(!p.empty());
    if (!p.empty()) {
        KONTROL_ESIT(177, p.at<uchar>(0, 0));
        KONTROL_ESIT(100, p.at<uchar>(1, 1));
        KONTROL_ESIT(255, parlat(p, 100).at<uchar>(0, 0));   // doyma: 277 değil 255
    }
    KONTROL_ESIT(77, a.at<uchar>(0, 0));       // girdi değişmedi

    kontrol::baslik("BGR → gri (OpenCV ile karşılaştır)");
    cv::Mat renkli(16, 16, CV_8UC3);
    cv::RNG rng(42);
    rng.fill(renkli, cv::RNG::UNIFORM, 0, 256);
    const cv::Mat benim = griye_cevir(renkli);
    cv::Mat opencv;
    cv::cvtColor(renkli, opencv, cv::COLOR_BGR2GRAY);
    KONTROL(!benim.empty() && benim.type() == CV_8UC1 && benim.size() == renkli.size());
    if (!benim.empty() && benim.size() == opencv.size() && benim.type() == opencv.type()) {
        cv::Mat fark;
        cv::absdiff(benim, opencv, fark);
        double en_buyuk = 0;
        cv::minMaxLoc(fark, nullptr, &en_buyuk);
        KONTROL(en_buyuk <= 1.0);              // yuvarlama farkı en fazla 1
    }
    cv::Mat saf_kirmizi(1, 1, CV_8UC3, cv::Scalar(0, 0, 255));   // Scalar da B, G, R sırasında
    const cv::Mat k = griye_cevir(saf_kirmizi);
    KONTROL(!k.empty() && k.at<uchar>(0, 0) == 76);

    kontrol::baslik("Goruntu ↔ cv::Mat");
    cv::Mat m;
    {
        Goruntu g(5, 3, 10);
        g.at(4, 2) = 250;                       // (x=4, y=2)
        m = goruntuden_mat(g);
    }                                           // g yok oldu; m hâlâ geçerli olmalı
    KONTROL(!m.empty() && m.rows == 3 && m.cols == 5);
    if (!m.empty() && m.rows == 3 && m.cols == 5) {
        KONTROL_ESIT(250, m.at<uchar>(2, 4));
        KONTROL_ESIT(10, m.at<uchar>(0, 0));
    }
    cv::Mat buyuk = cv::Mat::zeros(10, 10, CV_8UC1);
    buyuk.at<uchar>(4, 6) = 99;
    const cv::Mat roi = buyuk(cv::Rect(5, 3, 4, 2));   // x=5..8, y=3..4, sürekli DEĞİL
    KONTROL(!roi.isContinuous());
    const Goruntu g2 = mattan_goruntu(roi);
    KONTROL_ESIT(4, g2.genislik());
    KONTROL_ESIT(2, g2.yukseklik());
    if (g2.genislik() == 4 && g2.yukseklik() == 2) {
        KONTROL_ESIT(99, g2.at(1, 1));          // büyük görüntüde (x=6, y=4)
        KONTROL_ESIT(0, g2.at(0, 0));
    }

    return kontrol::sonuc();
}
