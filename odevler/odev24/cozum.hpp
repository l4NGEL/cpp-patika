#pragma once

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <vector>

// Sabit kapasiteli halka (dairesel) tampon. Bellek bir kez, kurucuda ayrılır; sonra hiç new yok.
// bas_: en eski elemanın yeri, adet_: kaç eleman var. Yazılacak yer: (bas_ + adet_) % kapasite.
// kapasite 0 ise std::invalid_argument.
class HalkaTampon {
public:
    explicit HalkaTampon(std::size_t kapasite);

    // Doluysa YENİ elemanı reddet (false). Hiçbir veri kaybolmamalıysa (komut kuyruğu) bu.
    bool it(int deger);
    // Doluysa EN ESKİ elemanın üstüne yaz; bir eleman düştüyse true döndür.
    // Gerçek zamanlı görüntüde bu: eski kare işe yaramaz, en yeniler kalsın.
    bool ustune_yaz(int deger);
    // En eskiyi çıkar. Boşsa false.
    bool cek(int& cikti);

    std::size_t boyut() const;
    std::size_t kapasite() const;
    bool bos() const;
    bool dolu() const;

private:
    std::vector<int> veri_;
    std::size_t bas_ = 0;
    std::size_t adet_ = 0;
};

// Kamera thread'i kare_geldi()/kare_dustu(), arayüz thread'i gelen()/dusen() çağırıyor.
// Birbirinden bağımsız iki sayaç: mutex gerekmez, std::atomic yeter.
class KareIstatistik {
public:
    void kare_geldi();
    void kare_dustu();
    std::uint64_t gelen() const;
    std::uint64_t dusen() const;

private:
    std::atomic<std::uint64_t> gelen_{0};
    std::atomic<std::uint64_t> dusen_{0};
};
