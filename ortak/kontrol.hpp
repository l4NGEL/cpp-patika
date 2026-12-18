// Çok küçük bir test aracı. gtest'in yaptığının özünü yapar; Ödev 29'da bunu
// nasıl yazdığımızı (makrolar, __FILE__, __LINE__) birlikte okuyacağız.
#pragma once

#include <cmath>
#include <iostream>
#include <string>

#if defined(_MSC_VER) && defined(_DEBUG)
#include <crtdbg.h>
#include <cstdlib>
#endif

namespace kontrol {

#if defined(_MSC_VER) && defined(_DEBUG)
// Debug derlemede dizi sınırı aşılırsa MSVC açılır pencere gösterip bekler.
// Bunun yerine hatayı konsola yazıp programı bitirsin.
struct PencereyiKapat {
    PencereyiKapat() {
        for (int tur : {_CRT_ASSERT, _CRT_ERROR}) {
            _CrtSetReportMode(tur, _CRTDBG_MODE_FILE);
            _CrtSetReportFile(tur, _CRTDBG_FILE_STDERR);
        }
        _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
    }
};
inline PencereyiKapat pencereyi_kapat_;
#endif

inline int& basarisiz() { static int n = 0; return n; }
inline int& toplam() { static int n = 0; return n; }

inline void raporla(bool tamam, const char* ifade, const char* dosya, int satir,
                    const std::string& ayrinti = "") {
    ++toplam();
    if (!tamam) {
        ++basarisiz();
        std::cout << "  [X] " << dosya << ":" << satir << "  " << ifade;
        if (!ayrinti.empty()) std::cout << "   (" << ayrinti << ")";
        std::cout << std::endl;  // hemen yaz: program sonra çökse de bu satır görünsün
    }
}

inline void baslik(const char* ad) { std::cout << "- " << ad << std::endl; }  // çökmeden önce görünsün

inline int sonuc() {
    std::cout << "\n" << (toplam() - basarisiz()) << "/" << toplam() << " kontrol geçti.\n";
    if (basarisiz() == 0) {
        std::cout << "YEŞİL: bugünkü ödev tamam. Şimdi GOREV.md'deki soruyu sesli anlat.\n";
        return 0;
    }
    std::cout << "KIRMIZI: " << basarisiz() << " kontrol başarısız. Yukarıdaki satırlara bak.\n";
    return 1;
}

}  // namespace kontrol

#define KONTROL(ifade) ::kontrol::raporla(static_cast<bool>(ifade), #ifade, __FILE__, __LINE__)

#define KONTROL_ESIT(beklenen, gercek)                                                     \
    do {                                                                                   \
        const auto b_ = (beklenen);                                                        \
        const auto g_ = (gercek);                                                          \
        ::kontrol::raporla(b_ == g_, #gercek " == " #beklenen, __FILE__, __LINE__,         \
                           "beklenen " + std::to_string(b_) + ", gelen " + std::to_string(g_)); \
    } while (0)

#define KONTROL_YAKIN(beklenen, gercek, tolerans)                                          \
    do {                                                                                   \
        const double b_ = (beklenen);                                                      \
        const double g_ = (gercek);                                                        \
        ::kontrol::raporla(std::fabs(b_ - g_) <= (tolerans), #gercek " ≈ " #beklenen,      \
                           __FILE__, __LINE__,                                             \
                           "beklenen " + std::to_string(b_) + ", gelen " + std::to_string(g_)); \
    } while (0)
