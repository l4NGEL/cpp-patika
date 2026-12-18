# Ödev 28 · Hattı birleştir: video → tespit → takip → çizim

**Süre:** ~50 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 28`

## Bugünün fikri
Şimdiye kadar parçaları ayrı ayrı yazdın. Bugün birleştiriyorsun:

```
VideoCapture → gri kare → tespit (Ödev 27) → Rect → Kutu → Takipci (Ödev 19) → izler → çizim
                              ⏱ tespit_ms                     ⏱ takip_ms
```

Hazır gelenler (dokunma, ama oku):
- `tespit.hpp`: Ödev 27'nin çalışan hâli (`tespit::on_plan_maskesi`, `tespit::kutulari_bul`).
- `takipci.hpp`, `takip_ortak.hpp`, `kutu.hpp`: Ödev 19'un çalışan takipçisi.

Senin işin **yapıştırıcı kod**: türleri birbirine çevirmek, sırayı kurmak, süreleri ölçmek, sonucu çizmek.
İş hayatında kodun büyük kısmı bu.

**Darboğaz.** Hat saniyede kaç kare işler? Bütün hattın süresi değil, aşama aşama süre ölç. En yavaş
aşamayı hızlandırmak işe yarar; ötekileri hızlandırmak yaramaz. Test sonunda iki aşamanın kare başına
süresi yazılıyor.

## Görev
`cozum.cpp`'de: `rect_to_kutu`, `kutu_to_rect`, `Hat::isle`, `Hat::ciz`, `video_kare_say`.

## İpuçları
<details><summary>İpucu 1</summary>Süre ölçmek için Ödev 21'deki gibi <code>std::chrono::steady_clock::now()</code> farkı; <code>duration&lt;double, std::milli&gt;</code>.</details>
<details><summary>İpucu 2</summary><code>kutu_to_rect</code>: <code>cv::Rect(cvRound(k.x), cvRound(k.y), cvRound(k.w), cvRound(k.h))</code>.</details>
<details><summary>İpucu 3</summary>Çizim: <code>cv::rectangle(bgr, r, cv::Scalar(0, 255, 0), 1);</code> ve <code>cv::putText(bgr, std::to_string(iz.id), {r.x, r.y - 3}, cv::FONT_HERSHEY_SIMPLEX, 0.4, cv::Scalar(0, 255, 0), 1);</code></details>

## Tuzak
- `cv::Scalar(0, 255, 0)` yeşildir çünkü sıra B, G, R.
- `VideoCapture::read` son karede false döner; `CAP_PROP_FRAME_COUNT` bazı biçimlerde tahmindir, güvenme.
- Ekrana çizdiğin kareyi tespite verme: yeşil çerçeve de "nesne" olur. Çizimi kopyaya yap.

## Zorlu ek (~25 dk)
1. Gerçek bir videoyla dene: `main` yaz, `cv::VideoCapture cap(0)` (web kamerası) ya da bir dosya; ilk 30
   kareyi ortalayarak arka planı öğren, sonra `cv::imshow` ile canlı izle.
2. Okuma ile işlemeyi Ödev 24'teki "eski kareyi düşür" tamponuyla iki thread'e ayır. Kaç kare düşüyor?

## Sesli anlat
> "Hattını aşama aşama anlat. Darboğazı nasıl buldun? Kamera 30 fps, hat 20 fps ise ne yaparsın?"

## Bu işte nerede karşına çıkar
`iha-takip` tam olarak bu hat: kamera → ön işleme → TensorRT YOLO → ByteTrack → gimbal. Mülakatta
"uçtan uca sistemini anlat, darboğaz neredeydi?" sorusuna bu ödevden sonra sayılarla cevap verebilirsin.
