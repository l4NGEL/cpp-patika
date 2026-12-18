# Ödev 04 · class: kendi Goruntu sınıfın

**Süre:** ~55 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 04`

## Bugünün fikri
2B bir görüntü bellekte **tek uzun bir dizi** olarak durur. Satırlar art arda dizilir (**satır-öncelikli**,
row-major). Genişliği `G` olan görüntüde `(x, y)` pikseli dizinin `y * G + x` indeksindedir.

```
x→ 0 1 2         bellek: [a b c | d e f]
y=0 a b c                 0 1 2   3 4 5
y=1 d e f        (2,1) = f → 1*3 + 2 = 5
```

`struct`'ta her şey dışarıya açıktır. `class`'ta veriyi `private` yaparız ve dışarıya yalnızca
**güvenli kapılar** (metotlar) açarız. Böylece kimse yanlışlıkla `veri_.resize(3)` yapıp genişlik
bilgisini bozamaz. Buna **sarmalama** (encapsulation) denir.

Sınıfın bildirimi `cozum.hpp`'de hazır, okuyup anla. Dikkat edeceğin üç şey:
- **Kurucu (constructor)** ve üye ilklendirme listesi: `Goruntu(...) : genislik_(g), ... { }`
- `at` iki kez yazılmış: biri `const` (okumak için), biri değil (yazmak için, referans döndürür).
- Fonksiyon sonundaki `const`, "bu metot nesneyi değiştirmez" sözüdür.

## Görev
`cozum.cpp`'deki metotları doldur:
1. **Kurucu:** genişlik ya da yükseklik `0` veya negatifse `std::invalid_argument` fırlat. Değilse
   `genislik * yukseklik` boyunda, her pikseli `baslangic` olan bir dizi oluştur.
2. `icinde_mi(x, y)`: koordinat görüntünün içinde mi?
3. `at(x, y)` (iki sürümü): içindeyse pikseli döndür, değilse `std::out_of_range` fırlat.
4. `doldur(deger)`: bütün pikselleri `deger` yap.

## İpuçları
<details><summary>İpucu 1</summary><code>std::vector&lt;std::uint8_t&gt;(n, deger)</code>: n elemanlı, hepsi deger olan dizi. İlklendirme listesinde <code>veri_(...)</code> diye kullanabilirsin.</details>
<details><summary>İpucu 2</summary>Fırlatmak: <code>throw std::invalid_argument("boyut pozitif olmalı");</code> (<code>&lt;stdexcept&gt;</code>)</details>
<details><summary>İpucu 3</summary>İki <code>at</code>'in gövdesi aynı. İndeks hesabını <code>indeks(x, y)</code> diye bir özel yardımcıya koymak tekrarı önler (bildirimde var).</details>

## Tuzak
İlklendirme listesinde `veri_`'yi `genislik_ * yukseklik_` ile kurarsan, üyelerin **sınıfta bildirildikleri
sırayla** kurulduğunu bil: `cozum.hpp`'de hangisi önce? Sıra yanlış olsaydı henüz kurulmamış bir sayıyla
çarpardın. (Bugünkü bildirimde sıra doğru, ama nedenini söyleyebilmelisin.)

Bir de: kurucuda boyutu kontrol etmeden diziyi kurarsan, `-3 * 4` bir `std::size_t`'ye çevrilince
devasa bir sayı olur ve program bellek isterken çöker.

## Zorlu ek (~20 dk)
`Goruntu kirp(int x, int y, int w, int h) const`: görüntünün bir dikdörtgen parçasını (ROI) yeni bir
`Goruntu` olarak döndür. Dikdörtgen görüntüden taşarsa `std::out_of_range` fırlat. Bildirimi sınıfa
ekle, gövdeyi yaz, `test.cpp`'deki `firlatir_mi` yardımcısını kullanarak 3 kontrol ekle.
Soru: `cv::Mat` ROI'si veriyi kopyalamaz, aynı belleği paylaşır. Seninki kopyalıyor. Avantajı/riski ne?

## Sesli anlat
> "Bir görüntüyü bellekte nasıl tutarsın? (x, y) pikselinin indeksi nedir? Görüntüyü satır satır
> dolaşmak neden sütun sütun dolaşmaktan hızlıdır?"

(Son sorunun cevabı önbellek, cache. Ödev 21'de ölçeceğiz.)

## Bu işte nerede karşına çıkar
`cv::Mat` tam olarak bu: satır-öncelikli bir tampon artı genişlik, yükseklik ve kanal bilgisi.
`mat.at<uchar>(y, x)` sırası da (satır, sütun), yani (y, x). Bunu karıştırmak klasik bir hatadır.
