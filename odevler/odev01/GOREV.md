# Ödev 01 · Piksel dizisi: vector, döngü, tamsayı bölmesi

**Süre:** ~45 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 01`

## Bugünün fikri
Gri bir görüntü aslında sadece sayılardan oluşan bir dizi: her piksel 0 (siyah) ile 255 (beyaz) arası.
C++'ta böyle bir diziyi `std::vector<int>` tutar.

```cpp
std::vector<int> p = {10, 200, 35};
p.size();      // 3  (türü std::size_t: işaretsiz bir tamsayı)
p[1];          // 200
for (int deger : p) { /* her elemanı sırayla gezer */ }
for (std::size_t i = 0; i < p.size(); ++i) { /* indeksle gezer */ }
```

Bir de şunu bil: **iki `int`'i bölersen sonuç `int` olur, küsurat atılır.**
`7 / 2` sonucu `3`'tür, `3.5` değil. `7 / 2.0` ya da `static_cast<double>(7) / 2` ise `3.5` olur.

## Görev
`cozum.cpp`'deki 4 fonksiyonu doldur (ne yapacakları `cozum.hpp`'de yazıyor):

1. `ortalama`: piksellerin ortalaması. Dizi boşsa `0.0`.
2. `en_parlak`: en büyük değer. Dizi boşsa `-1`.
3. `en_parlak_konum`: en büyük değerin **ilk** geçtiği indeks. Dizi boşsa `0`.
4. `esik_ustu_say`: değeri `esik`'ten **büyük** olan piksel sayısı (eşit olan sayılmaz).

Hazır fonksiyon kullanma (`std::max_element`, `std::accumulate` Ödev 09'da). Bugün döngüyü elle yaz.

## İpuçları (takılınca sırayla aç)
<details><summary>İpucu 1</summary>Toplamı bir değişkende biriktir. Ama toplam hangi türde olmalı? Bölerken ne olacak?</details>
<details><summary>İpucu 2</summary>En büyüğü bulurken başlangıç değeri olarak 0 değil, dizinin ilk elemanını al. Neden? (Tüm değerler negatif olsaydı?)</details>
<details><summary>İpucu 3</summary>"İlk geçtiği indeks": yalnız kesin büyükse (<code>&gt;</code>) güncelle, eşitse (<code>&gt;=</code>) değil.</details>

## Tuzak
Testlerden biri `{1, 2}` dizisinin ortalamasını `1.5` bekliyor. Senin kodun `1` döndürüyorsa nedenini
"Bugünün fikri"nin son paragrafında bulursun.

## Zorlu ek (~15 dk, testler yeşil olduktan sonra)
`histogram`: 0–255 arası pikseller için 256 elemanlı bir sayım dizisi döndüren fonksiyonu **kendin** ekle
(`cozum.hpp`'ye bildirim, `cozum.cpp`'ye gövde). Sonra `test.cpp`'de `return kontrol::sonuc();`'dan önce
en az 3 kendi `KONTROL_ESIT` satırını yaz. Biri boş dizi, biri hep aynı değer, biri 0 ve 255 uçları olsun.
Aralık dışı bir değer (300, -5) gelirse ne yapmalı? Karar ver ve yorum satırı olarak yaz.

## Sesli anlat (mülakat sorusu)
> "`for (int x : v)` ile `for (std::size_t i = 0; i < v.size(); ++i)` arasındaki fark ne? İndeks için
> neden `int` değil de `std::size_t` kullanılır, `int` kullanırsan derleyici ne der?"

## Bu işte nerede karşına çıkar
Kameradan gelen her kare bir piksel dizisi. Ortalama parlaklık otomatik pozlamada, eşik üstü sayısı
termal görüntüde "sıcak bölge var mı" sorusunda kullanılır.
