#include <stdexcept>

#include <opencv2/imgproc.hpp>

#include "cozum.hpp"
#include "kontrol.hpp"

// 120×80 sahne: gri 100 arka plan + gürültü (σ = 5).
cv::Mat sahne(cv::RNG& rng, int ek_parlaklik = 0) {
    cv::Mat s(80, 120, CV_8UC1, cv::Scalar(100 + ek_parlaklik));
    cv::Mat gurultu(s.size(), CV_16SC1);
    rng.fill(gurultu, cv::RNG::NORMAL, 0, 5);
    cv::Mat s16;
    s.convertTo(s16, CV_16SC1);
    s16 += gurultu;
    s16.convertTo(s, CV_8UC1);
    return s;
}

int main() {
    cv::RNG rng(7);
    const cv::Mat arka(80, 120, CV_8UC1, cv::Scalar(100));

    kontrol::baslik("maske: iki nesne, biri parlak biri karanlık");
    cv::Mat kare = sahne(rng);
    kare(cv::Rect(20, 30, 15, 10)).setTo(200);
    kare(cv::Rect(60, 10, 8, 20)).setTo(30);       // arka plandan KARANLIK: absdiff bunu da yakalar
    const cv::Mat maske = on_plan_maskesi(kare, arka, 40);
    KONTROL(!maske.empty() && maske.type() == CV_8UC1);
    if (!maske.empty()) {
        KONTROL_ESIT(15 * 10 + 8 * 20, cv::countNonZero(maske));
        KONTROL_ESIT(255, maske.at<uchar>(35, 25));
        KONTROL_ESIT(0, maske.at<uchar>(70, 100));
    }

    kontrol::baslik("açma: tek piksellik gürültü silinir");
    cv::Mat tuzlu = kare.clone();
    for (cv::Point p : {cv::Point(5, 5), cv::Point(100, 70), cv::Point(50, 60), cv::Point(110, 5)})
        tuzlu.at<uchar>(p) = 255;
    const cv::Mat m_acik = on_plan_maskesi(tuzlu, arka, 40, 3);
    const cv::Mat m_ham = on_plan_maskesi(tuzlu, arka, 40, 1);
    KONTROL(!m_acik.empty() && !m_ham.empty());
    if (!m_acik.empty() && !m_ham.empty()) {
        KONTROL_ESIT(310, cv::countNonZero(m_acik));
        KONTROL_ESIT(314, cv::countNonZero(m_ham));   // açmasız 4 gürültü pikseli kalır
    }
    bool firladi = false;
    try { (void)on_plan_maskesi(kare, cv::Mat(10, 10, CV_8UC1), 40); } catch (const std::invalid_argument&) { firladi = true; }
    KONTROL(firladi);

    kontrol::baslik("kontur → kutu");
    const std::vector<cv::Rect> kutular = kutulari_bul(maske.empty() ? cv::Mat::zeros(80, 120, CV_8UC1) : maske, 20);
    KONTROL_ESIT(std::size_t{2}, kutular.size());
    if (kutular.size() == 2) {
        KONTROL(kutular[0] == cv::Rect(20, 30, 15, 10));
        KONTROL(kutular[1] == cv::Rect(60, 10, 8, 20));
    }
    cv::Mat kucuklu = cv::Mat::zeros(80, 120, CV_8UC1);
    kucuklu(cv::Rect(10, 10, 6, 6)).setTo(255);     // alan 36
    kucuklu(cv::Rect(50, 50, 10, 10)).setTo(255);   // alan 100
    const auto filtreli = kutulari_bul(kucuklu, 50);
    KONTROL(filtreli.size() == 1 && filtreli[0] == cv::Rect(50, 50, 10, 10));

    kontrol::baslik("yöntemin sınırı: arka plana benzeyen nesne görünmez");
    cv::Mat soluk = sahne(rng);
    soluk(cv::Rect(40, 40, 20, 20)).setTo(110);    // arka plandan yalnız 10 parlak
    const cv::Mat m_soluk = on_plan_maskesi(soluk, arka, 40);
    KONTROL(!m_soluk.empty() && kutulari_bul(m_soluk, 20).empty());

    kontrol::baslik("ışık değişince arka planı güncellemek");
    cv::Mat arka_f;
    arka_plani_guncelle(arka_f, arka, 0.2);          // boş → arka ile başlar
    KONTROL(!arka_f.empty() && arka_f.type() == CV_32FC1);
    const cv::Mat aydinlik = sahne(rng, 60);        // bulut çekildi: her yer 60 parlak
    const cv::Mat m_once = on_plan_maskesi(aydinlik, arka, 40);
    KONTROL(!m_once.empty() && cv::countNonZero(m_once) > 9000);   // bütün kare "nesne" sanılır
    for (int i = 0; i < 30; ++i) arka_plani_guncelle(arka_f, sahne(rng, 60), 0.2);
    if (!arka_f.empty()) {
        cv::Mat arka8;
        arka_f.convertTo(arka8, CV_8UC1);
        KONTROL_YAKIN(160.0, cv::mean(arka8)[0], 1.0);
        const cv::Mat m_sonra = on_plan_maskesi(aydinlik, arka8, 40);
        KONTROL(!m_sonra.empty() && cv::countNonZero(m_sonra) == 0);
    }

    return kontrol::sonuc();
}
