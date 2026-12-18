#pragma once

#include <string>
#include <vector>

#include <opencv2/core.hpp>

#include "kutu.hpp"
#include "takipci.hpp"
#include "tespit.hpp"

// cv::Rect (tamsayı, sol üst köşe + boyut) ↔ Kutu (double). kutu_to_rect cvRound ile yuvarlar.
Kutu rect_to_kutu(const cv::Rect& r);
cv::Rect kutu_to_rect(const Kutu& k);

// Her aşamanın toplam süresi (ms) ve işlenen kare sayısı.
struct AsamaSureleri {
    double tespit_ms = 0;
    double takip_ms = 0;
    int kare = 0;
};

// Gri kare → tespit (tespit.hpp) → takip (takipci.hpp) → onaylı izler.
class Hat {
public:
    Hat(cv::Mat arka_plan, TakipAyari ayar = {}, int esik = 40, int min_alan = 30);

    // Bir kareyi işle, onaylı izleri döndür. Tespit ve takip sürelerini ayrı ayrı biriktir.
    std::vector<IzCikti> isle(const cv::Mat& gri_kare);

    // Renkli (BGR) karenin üstüne her ize yeşil (0, 255, 0) 1 piksel kalınlıkta dikdörtgen ve kimliğini yaz.
    static void ciz(cv::Mat& bgr, const std::vector<IzCikti>& izler);

    const AsamaSureleri& sureler() const { return sure_; }

private:
    cv::Mat arka_;
    Takipci takipci_;
    int esik_;
    int min_alan_;
    AsamaSureleri sure_;
};

// Video dosyasını sonuna kadar okuyup kare sayısını döndür. Açılamazsa -1.
int video_kare_say(const std::string& yol);
