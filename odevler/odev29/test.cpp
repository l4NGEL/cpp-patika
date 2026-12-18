#include <cstring>
#include <stdexcept>
#include <string>

#include "bekci.hpp"
#include "cozum.hpp"
#include "kontrol.hpp"

int main() {
    kontrol::Bekci bekci(15);

    kontrol::baslik("1. ortalama");
    KONTROL_YAKIN(2.5, ortalama({1, 2, 3, 4}), 1e-12);
    bool firladi = false;
    try { (void)ortalama({}); } catch (const std::invalid_argument&) { firladi = true; }
    KONTROL(firladi);

    kontrol::baslik("2. son_n");
    const std::vector<int> v = {1, 2, 3, 4, 5};
    KONTROL((son_n(v, 2) == std::vector<int>{4, 5}));
    KONTROL((son_n(v, 9) == v));

    kontrol::baslik("3. en_buyuk_alan_sonra_ekle");
    std::vector<Kutu> kutular = {{0, 0, 2, 2}, {0, 0, 10, 10}, {0, 0, 3, 3}};
    kutular.shrink_to_fit();          // kapasite dolu: push_back belleği taşır
    KONTROL_ESIT(100, en_buyuk_alan_sonra_ekle(kutular, Kutu{0, 0, 1, 1}));
    KONTROL_ESIT(std::size_t{4}, kutular.size());

    kontrol::baslik("4. ters_kopya");
    char* t = ters_kopya("kalman");
    KONTROL(std::string(t) == "namlak");
    delete[] t;

    kontrol::baslik("5. esik_ustu_say");
    KONTROL_ESIT(2, esik_ustu_say({5, 10, 15, 20}, 12));
    KONTROL_ESIT(0, esik_ustu_say({}, 0));

    kontrol::baslik("6. ikili_ara (sonsuz döngüye girerse bekçi durdurur)");
    const std::vector<int> s = {1, 3, 5, 7, 9, 11};
    KONTROL_ESIT(0, ikili_ara(s, 1));
    KONTROL_ESIT(5, ikili_ara(s, 11));
    KONTROL_ESIT(2, ikili_ara(s, 5));
    KONTROL_ESIT(-1, ikili_ara(s, 4));
    KONTROL_ESIT(-1, ikili_ara({}, 4));

    return kontrol::sonuc();
}
