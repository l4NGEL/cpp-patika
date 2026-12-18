#pragma once

#include <mutex>
#include <vector>

// v'yi `is_parcacigi` parçaya böl, her parçayı ayrı bir std::thread toplasın, hepsini join et, topla.
// Her thread kendi sonucunu AYRI bir yere yazsın (paylaşılan tek değişken yok → kilit gerekmez).
// is_parcacigi < 1 ise std::invalid_argument. Eleman sayısı thread sayısına bölünmeyebilir!
long long paralel_topla(const std::vector<int>& v, int is_parcacigi);

// Birden çok thread'in aynı anda artırabileceği sayaç.
class Sayac {
public:
    void artir();
    long long deger() const;

private:
    mutable std::mutex m_;  // mutable: const deger() de kilitleyebilsin
    long long n_ = 0;
};

// Kendi kilidi olan banka hesabı.
class Hesap {
public:
    explicit Hesap(long long bakiye) : bakiye_(bakiye) {}
    long long bakiye() const;

private:
    friend void transfer(Hesap& kaynak, Hesap& hedef, long long miktar);
    mutable std::mutex m_;
    long long bakiye_;
};

// kaynaktan hedefe para aktar. İki hesabın kilidini birlikte tut.
// Dikkat: bir thread transfer(a, b) yaparken diğeri transfer(b, a) yapabilir → kilitlenme (deadlock)!
void transfer(Hesap& kaynak, Hesap& hedef, long long miktar);
