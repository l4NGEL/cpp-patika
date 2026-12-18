#include <filesystem>
#include <set>

#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>

#include "cozum.hpp"
#include "kontrol.hpp"

// 160×100 sahne. Hedef 1: 12×12, y=40, sağa 3 px/kare. Hedef 2: 15. kareden itibaren x=120, y=70'te duruyor.
cv::Mat sahne(int t) {
    cv::Mat s(100, 160, CV_8UC1, cv::Scalar(100));
    s(cv::Rect(10 + 3 * t, 40, 12, 12)).setTo(220);
    if (t >= 15) s(cv::Rect(120, 70, 14, 14)).setTo(20);
    return s;
}

int main() {
    kontrol::baslik("Rect ↔ Kutu");
    const Kutu k = rect_to_kutu(cv::Rect(10, 20, 30, 40));
    KONTROL(k.x == 10 && k.y == 20 && k.w == 30 && k.h == 40);
    KONTROL(kutu_to_rect(Kutu{10.4, 19.6, 30.2, 39.5}) == cv::Rect(10, 20, 30, 40));

    kontrol::baslik("hat: tespit → takip, 30 kare");
    Hat hat(cv::Mat(100, 160, CV_8UC1, cv::Scalar(100)));
    int dogru_kare = 0;
    std::vector<IzCikti> son;
    for (int t = 0; t < 30; ++t) {
        son = hat.isle(sahne(t));
        if (t >= 2 && t < 15 && son.size() == 1 && son[0].id == 1) {
            const cv::Rect r = kutu_to_rect(son[0].kutu);
            const cv::Rect gercek(10 + 3 * t, 40, 12, 12);
            if ((r & gercek).area() >= 0.6 * gercek.area()) ++dogru_kare;   // kutu hedefin üstünde
        }
        if (t == 10) {
            KONTROL_ESIT(std::size_t{1}, son.size());
        }
    }
    KONTROL_ESIT(13, dogru_kare);                // t = 2..14 boyunca id 1 doğru yerde
    std::set<int> idler;
    for (const IzCikti& iz : son) idler.insert(iz.id);
    KONTROL((idler == std::set<int>{1, 2}));     // ikinci hedef kendi kimliğini aldı

    kontrol::baslik("aşama süreleri (darboğaz nerede?)");
    const AsamaSureleri s = hat.sureler();
    KONTROL_ESIT(30, s.kare);
    KONTROL(s.tespit_ms > 0.0);
    KONTROL(s.takip_ms >= 0.0);
    std::cout << "    tespit: " << s.tespit_ms / (s.kare ? s.kare : 1) << " ms/kare,  takip: "
              << s.takip_ms / (s.kare ? s.kare : 1) << " ms/kare\n";

    kontrol::baslik("çizim");
    cv::Mat bgr;
    cv::cvtColor(sahne(29), bgr, cv::COLOR_GRAY2BGR);
    Hat::ciz(bgr, son);
    bool yesil_var = false;
    for (const IzCikti& iz : son) {
        const cv::Rect r = kutu_to_rect(iz.kutu);
        const cv::Point p(r.x, r.y + r.height / 2);   // sol kenarın ortası
        if (cv::Rect(0, 0, bgr.cols, bgr.rows).contains(p))
            yesil_var = yesil_var || bgr.at<cv::Vec3b>(p) == cv::Vec3b(0, 255, 0);
    }
    KONTROL(yesil_var);

    kontrol::baslik("video oku");
    const std::string yol = (std::filesystem::temp_directory_path() / "patika_odev28.avi").string();
    {
        cv::VideoWriter yazici(yol, cv::VideoWriter::fourcc('M', 'J', 'P', 'G'), 10.0, cv::Size(160, 100), true);
        KONTROL(yazici.isOpened());
        for (int t = 0; t < 12; ++t) {
            cv::Mat renkli;
            cv::cvtColor(sahne(t), renkli, cv::COLOR_GRAY2BGR);
            yazici.write(renkli);
        }
    }
    KONTROL_ESIT(12, video_kare_say(yol));
    KONTROL_ESIT(-1, video_kare_say("boyle_bir_dosya_yok.avi"));
    std::filesystem::remove(yol);

    return kontrol::sonuc();
}
