#include <stdexcept>

#include "cozum.hpp"
#include "kontrol.hpp"

template <typename Hata, typename F>
bool firlatir_mi(F f) {
    try {
        f();
    } catch (const Hata&) {
        return true;
    } catch (...) {
        return false;
    }
    return false;
}

// 30 karelik sahne: tek hedef sağa gidiyor; [ortu_bas, ortu_son] karelerinde dedektör onu görmüyor
// (ama hedef gerçekte orada: gt listesinde var). sabit_yanlis: her karede aynı yerde yanlış tespit.
std::vector<Kare> sahne(int ortu_bas, int ortu_son, bool sabit_yanlis = false) {
    std::vector<Kare> s;
    for (int t = 0; t < 30; ++t) {
        const Kutu k = merkezden(50 + 4.0 * t, 100, 20, 20);
        Kare kare;
        kare.gt.push_back({7, k});
        if (t < ortu_bas || t > ortu_son) kare.tespitler.push_back(k);
        if (sabit_yanlis) kare.tespitler.push_back(Kutu{400, 400, 20, 20});
        s.push_back(kare);
    }
    return s;
}

int main() {
    kontrol::baslik("ID değişimi sayımı");
    using K = std::vector<std::vector<KareEslesme>>;
    KONTROL_ESIT(0, id_degisimi(K{{{1, 5}}, {{1, 5}}, {{1, 5}}}));
    KONTROL_ESIT(1, id_degisimi(K{{{1, 5}}, {{1, 5}}, {{1, 6}}, {{1, 6}}}));
    KONTROL_ESIT(0, id_degisimi(K{{{1, 5}}, {}, {}, {{1, 5}}}));          // ara vermek değişim değil
    KONTROL_ESIT(1, id_degisimi(K{{{1, 5}}, {}, {{1, 6}}}));              // ara + yeni kimlik: değişim
    KONTROL_ESIT(2, id_degisimi(K{{{1, 5}}, {{1, 6}}, {{1, 5}}}));        // gidip gelmek iki kez sayılır
    KONTROL_ESIT(2, id_degisimi(K{{{1, 5}, {2, 6}}, {{1, 6}, {2, 5}}}));  // iki hedef kimlik takası
    KONTROL_ESIT(0, id_degisimi(K{}));

    kontrol::baslik("MOTA");
    KONTROL_YAKIN(1.0, mota(0, 0, 0, 100), 1e-12);
    KONTROL_YAKIN(0.85, mota(10, 4, 1, 100), 1e-12);
    KONTROL_YAKIN(-1.0, mota(0, 200, 0, 100), 1e-12);   // MOTA negatif olabilir!
    KONTROL(firlatir_mi<std::invalid_argument>([] { (void)mota(0, 0, 0, 0); }));

    kontrol::baslik("değerlendirme: örtülme yok");
    const Metrikler temiz = degerlendir(sahne(100, 100), TakipAyari{});
    KONTROL_ESIT(30, temiz.gt_toplam);
    KONTROL_ESIT(28, temiz.tp);          // ilk 2 kare onay bekleniyor
    KONTROL_ESIT(2, temiz.fn);
    KONTROL_ESIT(0, temiz.fp);
    KONTROL_ESIT(0, temiz.idsw);

    kontrol::baslik("parametrenin etkisi: 4 karelik örtülme, max_kayip 2 mi 6 mı?");
    TakipAyari kisa;
    kisa.max_kayip = 2;
    TakipAyari uzun;
    uzun.max_kayip = 6;
    const Metrikler mk = degerlendir(sahne(10, 13), kisa);
    const Metrikler mu = degerlendir(sahne(10, 13), uzun);
    KONTROL_ESIT(1, mk.idsw);            // iz silindi, hedef yeni kimlikle döndü
    KONTROL_ESIT(0, mu.idsw);            // iz bekledi, aynı kimlikle devam
    KONTROL_ESIT(8, mk.fn);              // 2 (başlangıç) + 4 (örtülme) + 2 (yeni izin onayı)
    KONTROL_ESIT(6, mu.fn);
    KONTROL_YAKIN(1.0 - 9.0 / 30.0, mk.mota, 1e-12);
    KONTROL_YAKIN(1.0 - 6.0 / 30.0, mu.mota, 1e-12);

    kontrol::baslik("sabit yanlış tespit (parlama): FP olarak sayılır");
    const Metrikler yanlis = degerlendir(sahne(100, 100, true), TakipAyari{});
    KONTROL_ESIT(28, yanlis.fp);         // onaylanınca her kare ekrana çıkan sahte iz
    KONTROL(yanlis.mota < temiz.mota);

    return kontrol::sonuc();
}
