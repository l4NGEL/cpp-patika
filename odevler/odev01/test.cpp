#include "cozum.hpp"
#include "kontrol.hpp"

int main() {
    kontrol::baslik("ortalama");
    KONTROL_YAKIN(20.0, ortalama({10, 20, 30}), 1e-9);
    KONTROL_YAKIN(1.5, ortalama({1, 2}), 1e-9);  // tamsayı bölmesi tuzağı
    KONTROL_YAKIN(255.0, ortalama({255}), 1e-9);
    KONTROL_YAKIN(0.0, ortalama({}), 1e-9);

    kontrol::baslik("en_parlak");
    KONTROL_ESIT(200, en_parlak({10, 200, 35}));
    KONTROL_ESIT(7, en_parlak({7}));
    KONTROL_ESIT(-3, en_parlak({-5, -3, -9}));  // başlangıcı 0 yapma tuzağı
    KONTROL_ESIT(-1, en_parlak({}));

    kontrol::baslik("en_parlak_konum");
    KONTROL_ESIT(std::size_t{1}, en_parlak_konum({10, 200, 35}));
    KONTROL_ESIT(std::size_t{1}, en_parlak_konum({0, 9, 3, 9}));  // ilk geçen
    KONTROL_ESIT(std::size_t{0}, en_parlak_konum({}));

    kontrol::baslik("esik_ustu_say");
    KONTROL_ESIT(2, esik_ustu_say({10, 200, 35, 128, 129}, 128));  // eşit sayılmaz
    KONTROL_ESIT(0, esik_ustu_say({}, 0));
    KONTROL_ESIT(3, esik_ustu_say({1, 1, 1}, 0));

    return kontrol::sonuc();
}
