#pragma once

#include <condition_variable>
#include <cstddef>
#include <mutex>
#include <queue>

// Thread güvenli kuyruk: üretici koy(), tüketici al(). Kodun hepsi burada (şablon → başlıkta).
//
// al() kuyruk boşsa BEKLER (CPU yakmadan: condition_variable). İki durumda uyanır:
//   - bir eleman geldi        → elemanı `cikti`ya yaz, true döndür
//   - kuyruk kapatıldı ve boş → false döndür (tüketici döngüsü biter)
// Kapatıldıktan sonra içeride kalan elemanlar yine alınabilir; yeni koy() yok sayılır.
template <typename T>
class GuvenliKuyruk {
public:
    void koy(T deger) {
        (void)deger;
        // TODO: kilitle; kapalıysa çık; push; kilidi bırak; bekleyen BİR tüketiciyi uyandır
    }

    bool al(T& cikti) {
        (void)cikti;
        // TODO: unique_lock; cv_.wait(kilit, [koşul]); boş ve kapalıysa false; değilse front+pop, true
        return false;
    }

    // Beklemeden dener: eleman varsa alır ve true, yoksa hemen false.
    bool dene_al(T& cikti) {
        (void)cikti;
        // TODO
        return false;
    }

    void kapat() {
        // TODO: kilitle, kapali_ = true; bekleyen BÜTÜN tüketicileri uyandır
    }

    std::size_t boyut() const {
        // TODO
        return 0;
    }

private:
    mutable std::mutex m_;
    std::condition_variable cv_;
    std::queue<T> q_;
    bool kapali_ = false;
};
