#include "cozum.hpp"

#include <algorithm>
#include <cstring>
#include <stdexcept>

// UYARI: Bu dosyadaki her fonksiyonda bilerek bırakılmış bir hata var.
// Testi çalıştır, ilk hatayı oku (ASan raporu ya da başarısız KONTROL), düzelt, tekrar çalıştır.

double ortalama(const std::vector<int>& v) {
    int toplam = 0;
    for (int x : v) toplam += x;
    return toplam / v.size();
}

std::vector<int> son_n(const std::vector<int>& v, int n) {
    std::vector<int> r;
    const int bas = std::max(0, static_cast<int>(v.size()) - n);
    for (int i = bas; i <= static_cast<int>(v.size()); ++i) r.push_back(v[i]);
    return r;
}

int en_buyuk_alan_sonra_ekle(std::vector<Kutu>& v, Kutu yeni) {
    const Kutu& en_buyuk = *std::max_element(v.begin(), v.end(), [](const Kutu& a, const Kutu& b) {
        return a.w * a.h < b.w * b.h;
    });
    v.push_back(yeni);
    return en_buyuk.w * en_buyuk.h;
}

char* ters_kopya(const char* s) {
    const std::size_t n = std::strlen(s);
    char* r = new char[n];
    for (std::size_t i = 0; i < n; ++i) r[i] = s[n - 1 - i];
    r[n] = '\0';
    return r;
}

int esik_ustu_say(const std::vector<int>& v, int esik) {
    int n;
    for (int x : v)
        if (x > esik) ++n;
    return n;
}

int ikili_ara(const std::vector<int>& v, int x) {
    int lo = 0, hi = static_cast<int>(v.size()) - 1;
    while (lo <= hi) {
        const int orta = lo + (hi - lo) / 2;
        if (v[orta] == x) return orta;
        if (v[orta] < x) lo = orta;
        else hi = orta - 1;
    }
    return -1;
}
