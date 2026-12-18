
#include "cozum.hpp"

#include <algorithm>
#include <cstdint>
#include <vector>
// 1. İki sayının yerini değiştirir.
void takas(int& a, int& b) {
    int gecici = a;
    a = b;
    b = gecici;
}

// 2. Orijinal piksel dizisinin parlaklığını değiştirir.
//std::uint8_t	0–255 arası piksel türü
//& p	Orijinal diziyi değiştirme izni
void parlaklik_ekle(std::vector<std::uint8_t>& p, int miktar) {
    //- auto: Pikselin türünü C++ kendisi belirlesin.
    //- px: O an üzerinde çalıştığımız piksel.
    //- &: Kopyasını değil, dizideki gerçek elemanı kullan.
    for (auto& px : p) {
        int yeni_deger = static_cast<int>(px) + miktar;
        //std::clamp - Bu fonksiyon bir değeri belirlediğimiz aralıkta tutar.
        //std::clamp(deger, minimum, maksimum);
        yeni_deger = std::clamp(yeni_deger, 0, 255);

        px = static_cast<std::uint8_t>(yeni_deger);
    }
}

// 3. Orijinali değiştirmeden yeni bir dizi döndürür.
//const: Orijinal diziyi değiştirme.
//p değişmez çünkü const& ile okunur. kopya oluşturulur, değiştirilir ve döndürülür.
std::vector<std::uint8_t> parlaklik_eklenmis(
    const std::vector<std::uint8_t>& p, //geriye bir piksel dizisi döndüreceğini söylüyor.
    int miktar
) {
    auto kopya = p;

    parlaklik_ekle(kopya, miktar);

    return kopya;
}
