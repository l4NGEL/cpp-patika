// Thread'li ödevler için bekçi: test `saniye` içinde bitmezse "kilitlendi" yazıp programı bitirir.
// Deadlock ya da unutulmuş notify yüzünden testin dakikalarca asılı kalmasını önler.
#pragma once

#include <atomic>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <thread>

namespace kontrol {

class Bekci {
public:
    explicit Bekci(int saniye)
        : t_([this, saniye] {
              for (int i = 0; i < saniye * 20 && !bitti_; ++i)
                  std::this_thread::sleep_for(std::chrono::milliseconds(50));
              if (!bitti_) {
                  std::cout << "\n  [X] KİLİTLENDİ: test " << saniye
                            << " saniyede bitmedi. Deadlock ya da hiç uyandırılmayan bir bekleme var.\n"
                            << "KIRMIZI\n";
                  std::cout.flush();
                  std::_Exit(1);
              }
          }) {}
    ~Bekci() {
        bitti_ = true;
        t_.join();
    }
    Bekci(const Bekci&) = delete;
    Bekci& operator=(const Bekci&) = delete;

private:
    std::atomic<bool> bitti_{false};
    std::thread t_;
};

}  // namespace kontrol
