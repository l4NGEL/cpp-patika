#pragma once

#include <memory>
#include <string>
#include <vector>

// Bir görüntü satırında bulunan parça: [bas, son] (iki uç dahil).
struct Aralik {
    int bas;
    int son;
};

// Bütün dedektörlerin ortak arayüzü (soyut sınıf).
class Dedektor {
public:
    ~Dedektor() = default;  // DİKKAT: testlerden biri burada bir kelime eksik olduğunu söyleyecek

    virtual std::string ad() const = 0;
    virtual std::vector<Aralik> tespit(const std::vector<int>& satir) const = 0;
};

// Değeri esik'ten kesin büyük olan ARDIŞIK pikselleri tek bir aralık olarak döndürür.
class EsikDedektoru : public Dedektor {
public:
    explicit EsikDedektoru(int esik);
    std::string ad() const override;  // "esik"
    std::vector<Aralik> tespit(const std::vector<int>& satir) const override;

private:
    int esik_;
};

// Yerel tepe: değeri esik'ten büyük VE var olan her komşusundan KESİN büyük piksel -> {i, i}.
// (Düz tepe, yani yan yana iki eşit en büyük değer, tepe sayılmaz.)
class TepeDedektoru : public Dedektor {
public:
    explicit TepeDedektoru(int esik);
    std::string ad() const override;  // "tepe"
    std::vector<Aralik> tespit(const std::vector<int>& satir) const override;

private:
    int esik_;
};

// Fabrika: tur "esik" ya da "tepe" ise o dedektörü, değilse nullptr döndürür.
std::unique_ptr<Dedektor> dedektor_olustur(const std::string& tur, int esik);

// Bütün dedektörleri aynı satırda çalıştırıp bulunan toplam aralık sayısını döndürür.
int toplam_tespit(const std::vector<std::unique_ptr<Dedektor>>& dedektorler,
                  const std::vector<int>& satir);
