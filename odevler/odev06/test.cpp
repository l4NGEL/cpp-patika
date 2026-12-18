#include "cozum.hpp"
#include "kontrol.hpp"

// i. bayt; tampon o kadar büyük değilse -1 (test çökmesin diye).
int oku(const HamTampon& t, std::size_t i) { return i < t.boyut() && t.veri() ? t[i] : -1; }

int main() {
    kontrol::baslik("kurucu ve yıkıcı");
    {
        HamTampon a(4, 7);
        KONTROL_ESIT(std::size_t{4}, a.boyut());
        KONTROL_ESIT(7, oku(a, 3));
        KONTROL_ESIT(1, HamTampon::canli_sayisi());
    }
    KONTROL_ESIT(0, HamTampon::canli_sayisi());  // kapsam bitti: yıkıcı çalıştı mı?

    kontrol::baslik("kopya kurucu: derin mi sığ mı?");
    {
        HamTampon a(3, 7);
        HamTampon b(a);
        KONTROL_ESIT(2, HamTampon::canli_sayisi());
        KONTROL_ESIT(std::size_t{3}, b.boyut());
        KONTROL(a.veri() != b.veri());  // aynı belleği gösteriyorlarsa sığ kopya
        if (b.boyut() > 0 && b.veri()) b[0] = 99;
        KONTROL_ESIT(7, oku(a, 0));   // b'yi değiştirmek a'yı bozmamalı
        KONTROL_ESIT(99, oku(b, 0));
    }  // sığ kopyada burada aynı bellek iki kez silinir ve program çöker
    KONTROL_ESIT(0, HamTampon::canli_sayisi());

    kontrol::baslik("atama operatörü");
    {
        HamTampon c(2, 1);
        HamTampon d(5, 3);
        c = d;
        KONTROL_ESIT(std::size_t{5}, c.boyut());
        KONTROL_ESIT(3, oku(c, 4));
        KONTROL(c.veri() != d.veri());
        KONTROL_ESIT(2, HamTampon::canli_sayisi());  // atama yeni nesne yaratmaz

        HamTampon& ayni = c;
        c = ayni;  // kendine atama: önce silip sonra kopyalarsan, silinmiş bellekten okursun
        KONTROL_ESIT(std::size_t{5}, c.boyut());
        KONTROL_ESIT(3, oku(c, 4));
    }
    KONTROL_ESIT(0, HamTampon::canli_sayisi());

    return kontrol::sonuc();
}
