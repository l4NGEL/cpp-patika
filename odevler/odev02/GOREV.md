# Ödev 02 · Referans ve const: kopya mı, asıl mı?

**Süre:** ~45 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 02`

## Bugünün fikri
Dün fonksiyonlar `std::vector<int> pikseller` alıyordu. Bu **değerle geçirmek**: fonksiyon dizinin
bir **kopyasını** alır. 4K bir karede bu 8 milyondan fazla pikselin her çağrıda kopyalanması demek.

```cpp
void a(std::vector<int> v);         // kopya: içeride değiştirsen dışarıdaki değişmez
void b(std::vector<int>& v);        // referans: dışarıdakinin kendisi, değiştirirsen o değişir
void c(const std::vector<int>& v);  // const referans: kopya yok ama değiştirmek yasak
```

Kural: **büyük bir şeyi okuyacaksan `const&`, değiştireceksen `&`, küçük şeyleri (int, double) değerle
geçir.**

İkinci konu `std::uint8_t`: 0–255 arası, tam bir piksele yetecek kadar, 1 baytlık işaretsiz tamsayı.
Sınırı aşarsa **taşar ve başa döner**: `std::uint8_t x = 250; x += 10;` sonrası `x` 260 değil, **4** olur.

## Görev
1. `takas(a, b)`: iki `int`'in yerini değiştir. (Referansın en klasik örneği.)
2. `parlaklik_ekle(p, miktar)`: dizinin **kendisini** değiştir. Her piksele `miktar` ekle, sonucu
   0–255'e **kırp** (255'i aşan 255, 0'ın altı 0). `miktar` negatif de olabilir.
3. `parlaklik_eklenmis(p, miktar)`: aynı işi yap ama orijinale dokunma, **yeni** bir dizi döndür.
   2. fonksiyonu burada yeniden kullanabilirsin.

## İpuçları
<details><summary>İpucu 1</summary>Toplamayı <code>uint8_t</code> içinde yaparsan taşma olur. Önce <code>int</code>'e çevir, topla, kırp, sonra geri yaz.</details>
<details><summary>İpucu 2</summary><code>for (auto&amp; px : p)</code> yazarsan <code>px</code> dizideki elemanın kendisidir. <code>&amp;</code>'yi unutursan ne olur? Dene ve testin kırmızı kalmasını izle.</details>
<details><summary>İpucu 3</summary><code>parlaklik_eklenmis</code>: <code>const&amp;</code> ile aldığın diziyi kopyala (<code>auto kopya = p;</code>), kopyayı değiştir, döndür.</details>

## Tuzak
`for (auto px : p)` (ampersand yok) derlenir, hata vermez, ama hiçbir şeyi değiştirmez. C++'ın en
sinsi hatalarından biri. Bir kez bilerek yap, testin kırmızı kaldığını gör.

## Zorlu ek (~15 dk)
`kontrast(p, carpan)`: her pikseli 128 etrafında ölçekle: `128 + (px - 128) * carpan`, en yakın
tamsayıya yuvarla, 0–255'e kırp. `carpan` bir `double`. Bildirimi, gövdeyi ve 3 kendi kontrolünü yaz.
Soru: `std::lround` mı, `static_cast<int>(x + 0.5)` mı? Negatif sayıda ikisi aynı sonucu verir mi?

## Sesli anlat
> "Bir fonksiyon büyük bir görüntüyü parametre olarak alıyor. Değerle, referansla ve const referansla
> almanın farkını anlat. Hangisini ne zaman seçersin?"

## Bu işte nerede karşına çıkar
`iha-takip/cpp/src/kalman.cpp`'deki `void update(const Box& meas)` imzası tam bu: ölçüm okunuyor,
değiştirilmiyor, kopyalanmıyor. OpenCV'de de her yerde `const cv::Mat&` görürsün.
