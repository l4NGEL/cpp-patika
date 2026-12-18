# Ödev 09 · Lambda ve <algorithm>: döngüsüz C++

**Süre:** ~35 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 09`

## Bugünün fikri
Modern C++'ta çoğu döngü hazır bir algoritma + küçük bir **lambda** ile yazılır. Bu hem daha kısa
hem de niyeti daha açık ("sırala", "say", "sil").

```cpp
int esik = 5;
auto buyuk_mu = [esik](int x) { return x > esik; };   // [esik]: dışarıdaki değişkeni yakala (kopya)
std::count_if(v.begin(), v.end(), buyuk_mu);
std::sort(v.begin(), v.end(), [](const T& a, const T& b) { return a.k < b.k; });
```

Yakalama listesi: `[x]` kopya, `[&x]` referans, `[=]` her şey kopya, `[&]` her şey referans.

**erase-remove deyimi:** `std::remove_if` hiçbir şeyi silmez! Kalacakları başa toplar ve "yeni
son"u döndürür. Asıl silmeyi `erase` yapar:
```cpp
v.erase(std::remove_if(v.begin(), v.end(), kosul), v.end());
```
(C++20'de `std::erase_if(v, kosul)` tek satırda yapar. Biz C++17'deyiz.)

## Görev
Beş fonksiyon, **hiç elle döngü yazmadan**. Her biri tek satır (`return` dahil) olabilir.
1. `guvene_gore_sirala`: eşitlerin sırası korunmalı. Hangi sıralama bunu garanti eder?
2. `dusuk_guveni_ele`: erase-remove.
3. `sinif_say`: `std::count_if`.
4. `en_iyi_n`: `std::partial_sort` (ya da sırala + `resize`). `n > boyut` durumuna dikkat.
5. `ortalama_guven`: `std::accumulate` + lambda.

## İpuçları
<details><summary>İpucu 1</summary><code>std::sort</code> eşitlerin sırasını garanti etmez. <code>std::stable_sort</code> eder.</details>
<details><summary>İpucu 2</summary>Büyükten küçüğe sıralamak için karşılaştırıcıda <code>a.guven &gt; b.guven</code> yaz. <code>&gt;=</code> yazma: karşılaştırıcı "katı zayıf sıralama" olmalı, <code>&gt;=</code> tanımsız davranıştır.</details>
<details><summary>İpucu 3</summary><code>std::accumulate(b, e, 0.0, [](double top, const Tespit&amp; d) { ... })</code>. Başlangıç değerini <code>0</code> yazarsan toplam <code>int</code> olur ve kesirler kaybolur (Ödev 01'deki tuzağın kuzeni).</details>

## Tuzak
`std::accumulate(..., 0, ...)`: başlangıç değerinin türü sonucun türüdür. `0` ile `0.0` farkı
testte kırmızı olarak görünür.

## Zorlu ek (~15 dk)
`std::vector<std::vector<Tespit>> sinifa_gore_grupla(const std::vector<Tespit>& t, int sinif_sayisi)`:
her sınıfın tespitlerini ayrı bir listeye koy. Bunu yaz ve 3 kontrol ekle. Bunda döngü serbest.
Sonra aynı işi `std::map<int, std::vector<Tespit>>` ile yap. Hangisi ne zaman daha iyi?

## Sesli anlat
> "Lambda nedir, yakalama listesinde `[=]` ile `[&]` farkı ne, referansla yakalamanın riski ne?
> `std::sort` ile `std::stable_sort` farkı? `remove_if` neden tek başına silmez?"

## Bu işte nerede karşına çıkar
ByteTrack'in ilk adımı tam bu: tespitleri güvene göre "yüksek" ve "düşük" diye ayırmak. NMS'in
ilk adımı da güvene göre sıralamak (sonraki ödev, 10).
