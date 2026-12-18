#include "cozum.hpp"
#include "kontrol.hpp"

bool ayni(const std::vector<Aralik>& a, const std::vector<Aralik>& b) {
    if (a.size() != b.size()) return false;
    for (std::size_t i = 0; i < a.size(); ++i)
        if (a[i].bas != b[i].bas || a[i].son != b[i].son) return false;
    return true;
}

// Yıkıcısı çağrıldığında sayacı artıran deneme dedektörü.
int silinen_sayisi = 0;
class SayanDedektor : public Dedektor {
public:
    ~SayanDedektor() { ++silinen_sayisi; }
    std::string ad() const override { return "sayan"; }
    std::vector<Aralik> tespit(const std::vector<int>&) const override { return {{0, 0}}; }
};

int main() {
    const std::vector<int> satir = {0, 5, 9, 9, 2, 0, 7, 1};

    kontrol::baslik("EsikDedektoru");
    const EsikDedektoru esik(4);
    KONTROL(esik.ad() == "esik");
    KONTROL(ayni(esik.tespit(satir), {{1, 3}, {6, 6}}));
    KONTROL(ayni(esik.tespit({5, 5}), {{0, 1}}));  // satırın sonuna kadar süren aralık
    KONTROL(ayni(esik.tespit({}), {}));

    kontrol::baslik("TepeDedektoru");
    const TepeDedektoru tepe(4);
    KONTROL(tepe.ad() == "tepe");
    KONTROL(ayni(tepe.tespit(satir), {{6, 6}}));          // 9, 9 düz tepe: sayılmaz
    KONTROL(ayni(tepe.tespit({8, 1, 6, 2}), {{0, 0}, {2, 2}}));  // uçta tek komşu yeter
    KONTROL(ayni(tepe.tespit({3, 1, 3}), {}));            // esik altı

    kontrol::baslik("fabrika ve unique_ptr");
    auto a = dedektor_olustur("esik", 4);
    auto b = dedektor_olustur("tepe", 4);
    KONTROL(a != nullptr);
    KONTROL(b != nullptr);
    KONTROL(dedektor_olustur("yok", 4) == nullptr);
    if (a) KONTROL(a->ad() == "esik");  // taban sınıf işaretçisiyle türemiş sınıfın fonksiyonu
    if (b) KONTROL(b->ad() == "tepe");
    auto c = std::move(a);  // sahiplik devri: kopyalanamaz, taşınır
    KONTROL(a == nullptr);
    KONTROL(c != nullptr);

    kontrol::baslik("çok biçimlilik (polymorphism)");
    std::vector<std::unique_ptr<Dedektor>> hepsi;
    hepsi.push_back(std::move(c));
    hepsi.push_back(std::move(b));
    KONTROL_ESIT(3, toplam_tespit(hepsi, satir));

    kontrol::baslik("sanal yıkıcı");
    silinen_sayisi = 0;
    {
        std::unique_ptr<Dedektor> p = std::make_unique<SayanDedektor>();
    }  // unique_ptr<Dedektor> siler; türemiş sınıfın yıkıcısı çağrıldı mı?
    KONTROL_ESIT(1, silinen_sayisi);

    return kontrol::sonuc();
}
