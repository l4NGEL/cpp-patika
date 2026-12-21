# C++ Patikası: görüntü işleme / hedef takip işinde kullanılan C++

**Kamp: 1 hafta.** 6 gün × 5 ödev = 30 ödev, 7. gün tekrar ve final sahte mülakat. Sonunda her
satırını anlatabildiğin küçük bir takip hattı (görüntü → tespit → Kalman → eşleştirme → iz) ve koda
bakmadan cevaplayabildiğin bir C++ mülakat soruları seti olacak.

## Bir kamp günü (~5–6 saat)
| Süre | Ne | Nasıl |
|---|---|---|
| 20 dk | **Isınma** | Dünkü kartlarda "Bilemedim" dediğin sorular + dünkü ödevlerin mülakat sorusu, **koda bakmadan**. |
| ~4 saat | **5 ödev** | Ödev başına ~40–45 dk. Her 2 ödevde 10 dk mola. "Zorlu ek"ler yalnız vakit kalırsa. |
| 40 dk | **Dil kartları** | Günün 2–3 kartı (her kart 2 ödevi kapsar), tek tek soru: önce sesli cevapla, sonra aç, Bildim/Bilemedim. |
| 20 dk | **Sesli anlat + kayıt** | Günün en zor iki konusunu tahtaya anlatır gibi anlat, telefonla kaydet. Kazanımları işaretle. |

Gün uzarsa önce "Zorlu ek"i bırak; dil kartını ve sesli anlatımı bırakma. Mülakatta seni o ikisi kurtarır.

## Kurallar
1. **Yapay zekâya kodu yazdırma.** Takılırsan `GOREV.md`'deki ipuçlarını sırayla aç; her ipucu çözümü
   değil, bir sonraki adımı verir.
2. **Kırmızı → yeşil.** Her ödevin testi başta kırmızıdır. Testler yeşil olmadan ödev bitmez.
3. **Anlatamıyorsan bitmedi.** Testler yeşil olsa bile soruyu anlatamıyorsan ertesi günün ısınmasında
   ilk o gelir.
4. Bir gün yetişmezse kalan ödev ertesi günün başına kayar; 7. gün tampon olarak da kullanılır. Ödev atlanmaz.

## Hızlı kurulum (Windows)
```powershell
git clone https://github.com/l4NGEL/cpp-patika
cd cpp-patika
.\kurulum.ps1
```
`kurulum.ps1` sırayla şunları yapar: Visual Studio 2022'nin C++ derleyicisini ve CMake'i kontrol eder
(yoksa ne kuracağını söyler), OpenCV 4.14.0'ı resmî GitHub sürümünden indirip `ucuncu/opencv`'ye açar
(~200 MB; yalnız Ödev 26–28 kullanır, `-OpenCVYok` ile atlanır) ve Ödev 01'i derleyip dener.
Eigen 3.4.0 repoda hazır gelir (`ucuncu/eigen`, MPL2 lisansı).

Gerekenler: **Visual Studio 2022** (Community yeterli, "C++ ile masaüstü geliştirme" iş yükü) ve tarayıcı
arayüzü için **Python 3**. PowerShell betik çalıştırmaya izin vermiyorsa:
`powershell -ExecutionPolicy Bypass -File .\kurulum.ps1`

OpenCV'yi elle kurmak istersen: https://github.com/opencv/opencv/releases/tag/4.14.0 →
`opencv-4.14.0-windows.exe`'yi çalıştır, çıkan `opencv` klasörünü `ucuncu/` içine koy.

Çözümler: `main` dalındaki `cozum.cpp`'ler boş şablon. Benim çözümlerim `cozumlerim` dalında,
ödevleri bitirdikçe ekleniyor. Önce kendin dene.

## Çalışma arayüzü (önerilen)
`patika.cmd`'ye çift tıkla (ya da `python arayuz\sunucu.py`). Tarayıcıda açılır:
- **Solda** görev ve günün dil kartı,
- **Sağda** kodu yazdığın editör (`cozum.cpp`; `cozum.hpp` ve `test.cpp` sekmeleri de var),
- **Altta** test çıktısı. Kırmızı satıra ya da derleme hatasına tıklarsan ilgili satıra gider.

Kısayollar: **Ctrl+S** kaydet, **Ctrl+Enter** kaydet + derle + test et, **Tab** girinti.
Yeşile dönen ödevin yanında listede ✓ çıkar. Kapatmak için siyah pencerede Ctrl+C.

Sol panelde dört sekme var: **Görev**, **Kazanımlar** (o ödevin kazanımları; koda bakmadan
yapabildiğini işaretle, takıldığın yeri not al), **Dil kartı** ve **Patika** (30 ödevin hepsi: test
durumu ve kazanım oranı). İlerlemen `ilerleme.json`'a kaydedilir; kazanım listesi `kazanimlar.json`'da.
**Ctrl+B** sol paneli gizler/açar.
Dosyalar doğrudan `odevler/odevNN/` içine kaydedilir; VS Code ile de açıp düzenleyebilirsin.

## Komut satırından
```powershell
.\kontrol.ps1 01 02
```
Yalnız `cozum.cpp`'ye dokun (Zorlu ekte `test.cpp`'ye kendi kontrollerini de ekleyeceksin).

## Takvim
| Gün | Ödevler | Konu | Dil kartları |
|---|---|---|---|
| 1 | 01–05 | vector, referans, struct/IoU, class, 3×3 filtre | 01, 02, 03 |
| 2 | 06–10 | `new`/`delete`, `unique_ptr` + `virtual`, taşıma, `<algorithm>`, NMS | 03, 04, 05 |
| 3 | 11–15 | `Matris`, `template`, Eigen, 1B Kalman, **2B Kalman (F, P, Q, H, R, K)** | 06, 07, 08 |
| 4 | 16–20 | Mahalanobis, `Iz` + `unordered_map`, eşleştirme, mini takipçi, IDSW ölçümü | 08, 09, 10 |
| 5 | 21–25 | `chrono`/önbellek, `thread`/`mutex`, üretici-tüketici, halka tampon, bayt paketi | 11, 12, 13 |
| 6 | 26–30 | `cv::Mat`, arka plan farkı, hattı birleştir, debugger/ASan, prova | 13, 14, 15 |
| 🏁 | **Tekrar + final** | Sabah: bütün "Bilemedim"ler + Kalman'ı boş kâğıda türet. Öğleden sonra: 90 dk sahte mülakat (Ödev 30 + kartların hepsi, tahtada). | hepsi |

Hazır olanlar: **Ödev 01–30**, **kart 01–15**: kampın bütün ödevleri.
Üçüncü taraf kütüphaneler `ucuncu/` altında, kurulum gerekmez:
- **Eigen 3.4.0** (Ödev 13–16, 30): yalnız başlık dosyaları.
- **OpenCV 4.14.0** (Ödev 26–28): resmî Windows paketinin `build` klasörü. Derleme gereken DLL'leri exe'nin
  yanına kendisi kopyalar. Klasör yoksa CMake bu üç ödevi atlar, ötekiler derlenir.

Ödev 22–24, 29 ve 30 thread kullanıyor: test 15–20 saniyede bitmezse `ortak/bekci.hpp` "KİLİTLENDİ" yazıp
durdurur (deadlock ya da sonsuz döngü). Ödev 29 AddressSanitizer ile derlenir ve `cozum.cpp`'si bilerek bozuk gelir.

## İlerleme
Arayüzdeki **Patika** sekmesi her şeyi gösterir (test durumu, kazanımlar); veriler `ilerleme.json`'da.
