# Ödev 21 · Süre ölçmek: chrono ve önbellek

**Süre:** ~40 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 21`

## Bugünün fikri
Gerçek zamanlı görüntü işlemede soru hep aynı: "Bu kare 33 ms'ye (30 fps) sığıyor mu?" Cevabı tahminle
değil, **ölçerek** verirsin. C++'ta ölçmenin aracı `<chrono>`:

```cpp
auto bas = std::chrono::steady_clock::now();
is_yap();
auto bit = std::chrono::steady_clock::now();
double ms = std::chrono::duration<double, std::milli>(bit - bas).count();
```

- `steady_clock`: hiç geri gitmez. Süre ölçmek için bu.
- `system_clock`: duvar saati; saat ayarlanınca geri gidebilir. Zaman damgası için.

**Önbellek (cache).** İşlemci RAM'den tek tek bayt değil, 64 baytlık **satırlar** halinde okur. Ardışık
elemanları dolaşırsan bir okuma 16 `int`'i birden getirir. Matrisi satır satır saklayıp **sütun sütun**
dolaşırsan her adım 2048 × 4 bayt ileri atlar; her eleman için yeni bir satır getirilir. İki döngü de
aynı toplamı bulur, aynı sayıda toplama yapar, ama biri birkaç kat yavaştır.

`cv::Mat` de satır satır saklanır. Piksel döngüsünde dış döngü `y`, iç döngü `x` olmalı.

## Görev
`cozum.cpp`'de:
1. `Zamanlayici`: kurucu ve `sifirla()` başlangıcı kaydeder, `gecen_ms()` geçen süreyi döndürür.
2. `olc_ms(f, tekrar)`: f'yi `tekrar` kez ölç, en kısasını döndür.
3. `satir_satir_topla` ve `sutun_sutun_topla`.

Testin son bölümü iki süreyi ve oranı ekrana yazar. Sayılara bak.

## İpuçları
<details><summary>İpucu 1</summary><code>olc_ms</code> içinde bir <code>Zamanlayici</code> kullanabilirsin. En kısa için başlangıç değeri <code>std::numeric_limits&lt;double&gt;::infinity()</code> (<code>&lt;limits&gt;</code>).</details>
<details><summary>İpucu 2</summary>Toplamı <code>long long</code>'da tut. İki milyarlık iki <code>int</code>'in toplamı <code>int</code>'e sığmaz (testte var).</details>
<details><summary>İpucu 3</summary><code>i * sutun + j</code>'de <code>i</code> ve <code>sutun</code> <code>int</code>; büyük matriste çarpım taşabilir. <code>static_cast&lt;std::size_t&gt;(i) * sutun + j</code> daha güvenli.</details>

## Tuzak
- **Debug'da ölçme.** Bu patika Debug derliyor: optimizasyon kapalı, `vector` sınır kontrolü açık.
  Release (`/O2`) aynı kodu 5–20 kat hızlı çalıştırabilir. Performans sayısı söylerken hangi derlemede
  ölçtüğünü de söyle.
- **Ölçmeden optimize etme.** Önce darboğazı ölç (profiler ya da zamanlayıcı), sonra onu düzelt.
- Release'te derleyici sonucu kullanılmayan bir döngüyü tamamen silebilir. Test bu yüzden sonucu
  `s1`'e yazıyor.

## Zorlu ek (~20 dk)
1. Release'te dene: `cmake --build build --config Release --target odev21` ve
   `build\Release\odev21.exe`. Oran ne oldu? Süreler kaç kat değişti?
2. N'yi 256, 1024, 4096 yap. Küçük matris önbelleğe sığınca oran nasıl değişiyor?

## Sesli anlat
> "Bir fonksiyonun süresini C++'ta nasıl ölçersin? Neden steady_clock? Görüntüyü sütun sütun dolaşmak
> neden yavaş? Debug'da ölçtüğün sayıyı neden rapora yazmazsın?"

## Bu işte nerede karşına çıkar
`iha-takip`'te TensorRT çıkarımı, ön işleme ve takip için kare başına ayrı süre ölçtün. Mülakatta
"pipeline'da darboğaz neredeydi, nasıl buldun?" sorusunun cevabı bu ölçüm.
