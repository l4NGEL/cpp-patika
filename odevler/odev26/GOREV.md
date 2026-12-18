# Ödev 26 · cv::Mat: OpenCV'nin görüntüsü

**Süre:** ~45 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 26`

## Bugünün fikri
Ödev 04'te kendi `Goruntu` sınıfını yazdın. `cv::Mat` aynı fikrin endüstri sürümü: satır satır duran
tek bir bellek bloğu, üstüne satır/sütun/tür bilgisi.

```cpp
cv::Mat m(yukseklik, genislik, CV_8UC1, cv::Scalar(0));   // DİKKAT: önce satır (y), sonra sütun (x)
m.at<uchar>(y, x) = 255;                                  // gri piksel
cv::Vec3b& p = renkli.at<cv::Vec3b>(y, x);                 // renkli: p[0]=B, p[1]=G, p[2]=R
const uchar* satir = m.ptr<uchar>(y);                     // hızlı döngü için satır işaretçisi
```

| Tür | Anlamı |
|---|---|
| `CV_8UC1` | 8 bit işaretsiz, 1 kanal (gri) |
| `CV_8UC3` | 8 bit, 3 kanal (BGR, RGB değil!) |
| `CV_32FC1` | 32 bit ondalık, 1 kanal |

**Referans sayımı.** `cv::Mat b = a;` pikselleri kopyalamaz; ikisi aynı belleği paylaşır (`shared_ptr`
gibi). `b`'yi değiştirirsen `a` da değişir. Bağımsız kopya için `a.clone()` ya da `a.copyTo(b)`.
Bu yüzden Mat'i değerle geçirmek ucuzdur, ama "girdiyi değiştirmeyeceğim" diyorsan clone et.

**ROI.** `m(cv::Rect(x, y, w, h))` yeni bir Mat başlığı döndürür ama veriyi kopyalamaz: büyük görüntünün
bir parçasına bakan pencere. Satırları arası boşluklu olduğu için `isContinuous()` false olabilir.

## Görev
`cozum.cpp`'de: `dikdortgen_ciz`, `ortalama_parlaklik`, `parlat`, `griye_cevir`, `goruntuden_mat`,
`mattan_goruntu`. `goruntu.hpp` Ödev 04'ün çalışan hâli; dokunma.

## İpuçları
<details><summary>İpucu 1</summary>Taşan dikdörtgen için: <code>r &amp;= cv::Rect(0, 0, genislik, yukseklik);</code> iki dikdörtgenin kesişimini verir.</details>
<details><summary>İpucu 2</summary><code>parlat</code>: <code>cv::saturate_cast&lt;uchar&gt;(p + k)</code> 255'i geçeni 255'e, 0'ın altını 0'a sabitler. (Tek satırlık yol: <code>gri + cv::Scalar(k)</code>; ama bugün döngüyle yaz.)</details>
<details><summary>İpucu 3</summary><code>goruntuden_mat</code>: Mat'i <code>CV_8UC1</code> olarak kur, <code>g.veri()</code>'yi <code>std::memcpy(m.data, ...)</code> ile kopyala. Mat'i <code>cv::Mat(h, w, CV_8UC1, (void*)g.veri().data())</code> ile kopyasız sararsan g yok olunca Mat boşluğu gösterir (test bunu yakalar).</details>

## Tuzak
- `cv::Mat(genislik, yukseklik, ...)`: sıra ters. Kare olmayan görüntüde testler hemen yakalar.
- `at<uchar>` ile `CV_8UC3` okumak: yanlış tür, yanlış piksel. `at`'nin şablon türü Mat'in türüyle eşleşmeli.
- Renk sırası: OpenCV BGR. `cv::imread` BGR verir, çoğu derin öğrenme modeli RGB ister.

## Zorlu ek (~20 dk)
1. `ortalama_parlaklik`'i `at` ile ve `ptr` ile ayrı ayrı yaz, 4000×3000 görüntüde Release'te ölç (Ödev 21).
2. `cv::mean`, `cv::countNonZero`, `cv::minMaxLoc`'u dene: kendi döngünle aynı sonucu veriyor mu?

## Sesli anlat
> "cv::Mat bellekte nasıl durur? `Mat b = a` ile `a.clone()` farkı ne? ROI nedir, neden kopya değildir?
> OpenCV'de renk sırası ne?"

## Bu işte nerede karşına çıkar
Görüntü işleme kodunun neredeyse tamamı Mat üzerinde. `iha-takip`'te kameradan gelen Mat'i TensorRT'ye
vermeden önce BGR→RGB, boyutlandırma ve normalize ettin; `eoir-fuzyon`'da EO ve IR Mat'lerini hizaladın.
