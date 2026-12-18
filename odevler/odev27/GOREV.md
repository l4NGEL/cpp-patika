# Ödev 27 · Arka plan farkı → kutular

**Süre:** ~45 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 27`

## Bugünün fikri
Derin öğrenme olmadan, sabit kamerada hareketli nesne bulmanın en basit yolu:

```
kare ──┐
       ├─ |kare − arka| ─ eşik ─ morfolojik açma ─ konturlar ─ sınırlayıcı kutular
arka ──┘
```

1. **Fark:** `cv::absdiff`. Mutlak değer: arka plandan hem parlak hem karanlık nesne yakalanır.
2. **Eşik:** `cv::threshold(fark, maske, esik, 255, cv::THRESH_BINARY)`. Gürültüden büyük, nesneden küçük.
3. **Açma (opening):** önce erozyon (küçük lekeleri sil), sonra genleşme (kalanları eski boyuna getir).
   `cv::morphologyEx(..., cv::MORPH_OPEN, cekirdek)`.
4. **Kontur:** `cv::findContours(maske, konturlar, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE)`, her biri
   için `cv::boundingRect`.

**Arka plan güncelleme.** Güneş bulutun arkasına girince bütün kare değişir; sabit arka planla her şey
"nesne" olur. Çözüm: arka planı yavaşça güncelle: `arka = (1 − α) · arka + α · kare` (`cv::accumulateWeighted`).
α küçükse yavaş uyum; α büyükse duran bir nesne de arka plana karışır.

## Görev
`cozum.cpp`'de: `on_plan_maskesi`, `kutulari_bul`, `arka_plani_guncelle`.

## İpuçları
<details><summary>İpucu 1</summary>Çekirdek: <code>cv::getStructuringElement(cv::MORPH_RECT, cv::Size(acma, acma))</code>.</details>
<details><summary>İpucu 2</summary>Sıralama: <code>std::sort</code> ve <code>[](const cv::Rect&amp; a, const cv::Rect&amp; b) { return a.x != b.x ? a.x &lt; b.x : a.y &lt; b.y; }</code></details>
<details><summary>İpucu 3</summary><code>accumulateWeighted</code> hedefin <code>CV_32F</code> olmasını ister; ilk çağrıda <code>kare.convertTo(arka_f32, CV_32F)</code>.</details>

## Tuzak
- Eski OpenCV sürümlerinde `findContours` girdiyi değiştirirdi; maskeyi sonra kullanacaksan `clone()` ver.
- Eşiği gürültüye göre seçmeden sabitlemek: gece kamerasında gürültü 3 kat artar.

## Yöntemin sınırları (mülakat sorusu)
Testlerin bir bölümü bilerek **başarısızlığı** gösteriyor:
- Arka plana benzeyen nesne görünmez (kamuflaj).
- Kamera hareket ederse her şey değişir: önce kamera hareketi telafisi gerekir (`iha-takip`'teki CMC).
- Duran nesne zamanla arka plana karışır; gölgeler nesne sanılır; birbirine değen iki nesne tek kutu olur.
Bu yüzden sahada genelde derin öğrenme dedektörü kullanılır; bu yöntem hızlı ön işleme ya da sabit
kameralı basit sahneler içindir. OpenCV'de daha sağlam bir hazır sürümü var: `cv::createBackgroundSubtractorMOG2`.

## Zorlu ek (~20 dk)
1. Aynı testi MOG2 ile dene: `auto mog = cv::createBackgroundSubtractorMOG2(); mog->apply(kare, maske);`
2. Açma yerine kapama (`MORPH_CLOSE`) ne yapar? Hangi durumda gerekir?

## Sesli anlat
> "Sabit kamerada hareketli nesneyi derin öğrenmesiz nasıl bulursun? Morfolojik açma neden? Bu yöntem
> hangi koşullarda çalışmaz?"

## Bu işte nerede karşına çıkar
Mülakatta "klasik görüntü işleme biliyor musun?" sorusunun cevabı. Yarın bu tespiti Ödev 19'daki takipçiye
bağlayacaksın.
