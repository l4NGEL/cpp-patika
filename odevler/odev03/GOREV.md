# Ödev 03 · struct ile kutu: alan, kesişim, IoU

**Süre:** ~50 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 03`

## Bugünün fikri
Bir dedektörün çıktısı bir **kutu**: sol üst köşe `(x, y)`, genişlik `w`, yükseklik `h`. Dört sayıyı
ayrı ayrı taşımak yerine onları bir `struct` içinde bir arada tutarız:

```cpp
struct Kutu {
    double x, y, w, h;   // görüntüde y aşağı doğru büyür
};
Kutu k{10, 20, 30, 40};  // x=10, y=20, w=30, h=40
k.w * k.h;               // alan
```

**IoU (Intersection over Union)** iki kutunun ne kadar örtüştüğünü 0 ile 1 arasında bir sayıyla söyler:
`kesişim alanı / birleşim alanı`. Birleşim = `alan(a) + alan(b) - kesişim`.
Takipte "bu tespit hangi ize ait?" sorusunun en temel cevabı bu.

## Görev
1. `alan(k)`: kutunun alanı. Genişlik ya da yükseklik negatifse alan `0`.
2. `kesisim_alani(a, b)`: iki kutunun ortak bölgesinin alanı. Örtüşmüyorlarsa `0`.
3. `iou(a, b)`: yukarıdaki formül. Birleşim `0` ise (iki kutu da sıfır alanlıysa) `0` döndür.
4. `merkez_x(k)`, `merkez_y(k)`: kutunun merkezi. (Kalman'daki `cx, cy` bunlar.)

## İpuçları
<details><summary>İpucu 1</summary>Kesişim de bir kutu. Sol kenarı iki sol kenarın <b>büyüğü</b>, sağ kenarı iki sağ kenarın <b>küçüğü</b>. Üst ve alt kenar için de aynı mantık.</details>
<details><summary>İpucu 2</summary>Sağ kenar <code>x + w</code>. Kesişim genişliği <code>sag - sol</code>; bu negatifse kutular örtüşmüyor demektir.</details>
<details><summary>İpucu 3</summary><code>std::max</code> ve <code>std::min</code> <code>&lt;algorithm&gt;</code> başlığında. Negatif genişliği <code>std::max(0.0, ...)</code> ile sıfırla.</details>

## Tuzak
İki kutu hiç örtüşmüyorsa hem genişlik hem yükseklik negatif çıkabilir; **negatif × negatif = pozitif**
olduğu için sahte bir kesişim alanı bulursun. Testlerden biri tam bunu yakalıyor.

## Zorlu ek (~15 dk)
`kapsayan_kutu(a, b)`: iki kutuyu birden içine alan en küçük kutu. Bunu ve 3 kendi kontrolünü yaz.
Sonra şunu düşün ve sesli anlat: iki kutu hiç örtüşmüyorsa IoU hep 0'dır, yani "ne kadar uzaklar"
bilgisi kaybolur. GIoU bu kapsayan kutuyu kullanarak bunu nasıl düzeltir?

## Sesli anlat
> "IoU nedir, neden 0 ile 1 arasındadır? Takipte hangi soruyu cevaplamak için kullanılır? Küçük
> hedeflerde (8–10 piksel drone gibi) IoU'nun zayıf yanı ne?"

(Son sorunun cevabı için ipucu: hedef bir karede 5 piksel kaysa IoU ne olur? `iha-takip`'te bu yüzden
merkez uzaklığı da kullanılıyor.)

## Bu işte nerede karşına çıkar
NMS, ByteTrack eşleştirmesi, mAP hesabı: hepsinin içinde bu fonksiyon var.
