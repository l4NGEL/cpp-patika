#include <algorithm>
#include <atomic>
#include <chrono>
#include <string>
#include <thread>
#include <vector>

#include "bekci.hpp"
#include "cozum.hpp"
#include "kontrol.hpp"

using namespace std::chrono_literals;

int main() {
    kontrol::Bekci bekci(20);

    kontrol::baslik("tek thread: sıra (FIFO) ve dene_al");
    GuvenliKuyruk<int> q;
    int x = -1;
    KONTROL(!q.dene_al(x));
    q.koy(1); q.koy(2); q.koy(3);
    KONTROL_ESIT(std::size_t{3}, q.boyut());
    KONTROL(q.dene_al(x) && x == 1);
    KONTROL(q.al(x) && x == 2);
    KONTROL_ESIT(std::size_t{1}, q.boyut());

    kontrol::baslik("kapatınca: kalanlar alınır, sonra false");
    q.kapat();
    q.koy(99);                        // kapalı kuyruğa koy yok sayılır
    KONTROL(q.al(x) && x == 3);
    KONTROL(!q.al(x));                // boş + kapalı: beklemeden false

    kontrol::baslik("bekleyen tüketici, eleman gelince uyanır");
    {
        GuvenliKuyruk<std::string> k;
        std::string alinan;
        bool sonuc = false;
        std::thread tuketici([&] { sonuc = k.al(alinan); });
        std::this_thread::sleep_for(50ms);   // tüketici şimdi al()'da bekliyor
        k.koy("kare-42");
        tuketici.join();
        KONTROL(sonuc);
        KONTROL(alinan == "kare-42");
    }

    kontrol::baslik("kapat(), bekleyen bütün tüketicileri uyandırır");
    {
        GuvenliKuyruk<int> k;
        std::atomic<int> false_donen{0};
        std::vector<std::thread> th;
        for (int i = 0; i < 3; ++i)
            th.emplace_back([&] { int d; if (!k.al(d)) ++false_donen; });
        std::this_thread::sleep_for(50ms);
        k.kapat();
        for (auto& t : th) t.join();      // biri bile uyanmazsa burada asılı kalır → bekçi
        KONTROL_ESIT(3, false_donen.load());
    }

    kontrol::baslik("2 üretici × 20000, 3 tüketici: her eleman tam bir kez");
    {
        GuvenliKuyruk<int> k;
        std::vector<std::vector<int>> toplanan(3);
        std::vector<std::thread> tuketiciler;
        for (int c = 0; c < 3; ++c)
            tuketiciler.emplace_back([&k, &toplanan, c] { int d; while (k.al(d)) toplanan[c].push_back(d); });
        std::thread u1([&] { for (int i = 0; i < 20000; ++i) k.koy(i); });
        std::thread u2([&] { for (int i = 20000; i < 40000; ++i) k.koy(i); });
        u1.join();
        u2.join();
        k.kapat();                        // üreticiler bitti → tüketiciler kalanları alıp çıksın
        for (auto& t : tuketiciler) t.join();
        std::vector<int> hepsi;
        for (auto& v : toplanan) hepsi.insert(hepsi.end(), v.begin(), v.end());
        std::sort(hepsi.begin(), hepsi.end());
        KONTROL_ESIT(std::size_t{40000}, hepsi.size());
        bool tam = hepsi.size() == 40000;
        for (int i = 0; tam && i < 40000; ++i) tam = hepsi[i] == i;
        KONTROL(tam);                     // kayıp ya da çift yok
        bool sirali = true;               // tek üreticinin sırası tek tüketicide korunur
        for (auto& v : toplanan)
            for (std::size_t i = 1; i < v.size(); ++i)
                if ((v[i - 1] < 20000) == (v[i] < 20000) && v[i - 1] > v[i]) sirali = false;
        KONTROL(sirali);
    }

    return kontrol::sonuc();
}
