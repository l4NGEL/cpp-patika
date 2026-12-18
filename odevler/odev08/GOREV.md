# Ödev 08 · Kopyalama ve taşıma: std::move, RVO, noexcept

**Süre:** ~40 dk · **Dokunacağın dosyalar:** `cozum.cpp` (+ `cozum.hpp`'de iki kelime) · **Çalıştır:** `.\kontrol.ps1 08`

## Bugünün fikri
Saniyede 30 kare, her biri birkaç MB. Bir kareyi her fonksiyona verişte kopyalarsan zamanın
kopyalamaya gider. C++11'in cevabı **taşıma** (move). Kopyalamak yerine kaynağın tamponunu
"çal", kaynağı boş ama geçerli bir hâlde bırak.

```cpp
Kare b = a;             // kopya kurucu: a'nın tamponu kopyalanır, pahalı
Kare c = std::move(a);  // taşıma kurucu: a'nın tamponu c'ye geçer, ucuz; a artık boş
```

`std::move` hiçbir şey taşımaz. Yalnızca "bu nesneyi taşınabilir say" diye bir tür dönüşümü
yapar (`Kare&&`, sağ değer referansı). Taşımayı **taşıma kurucusu** yapar.

**RVO:** `return yerel_nesne;` yazdığında derleyici çoğu zaman nesneyi doğrudan çağıranın yerinde
kurar. Ne kopya olur ne taşıma. Bu yüzden `return std::move(yerel);` yazmak çoğu zaman **zararlıdır**.

**Beşler kuralı:** yıkıcı + 2 kopya + 2 taşıma.

## Görev
1. Kurucu ve dört özel üye fonksiyonu yaz. Taşırken `veri_`'yi de `std::move` ile taşı. Sayaçları artırmayı unutma.
2. `kare_uret`: yerel bir `Kare` oluştur ve döndür. Kopya olmamalı.
3. `kareleri_topla`: `reserve` + `emplace_back` (ya da `push_back(Kare(...))`). Kopya olmamalı.
4. **Son test ("noexcept") kırmızı kalacak.** `cozum.hpp`'de taşıma kurucusu ve taşıma ataması
   bildirimlerine eksik olan kelimeyi ekle (`cozum.cpp`'deki tanımlara da).

## İpuçları
<details><summary>İpucu 1</summary>Taşıma kurucusu: <code>: id_(diger.id_), veri_(std::move(diger.veri_)) { ++tasima_; }</code>. Neden <code>veri_(diger.veri_)</code> değil? O ne yapardı?</details>
<details><summary>İpucu 2</summary>Atama operatörleri <code>*this</code> döndürür. Kopya atamada kendine atama burada sorun çıkarmaz, çünkü <code>vector</code>'ün kendi ataması güvenli.</details>
<details><summary>İpucu 3 (noexcept)</summary><code>std::vector</code> büyürken elemanları yeni belleğe aktarır. Taşıma sırasında istisna fırlarsa eski hâle dönemez. Bu yüzden taşıma kurucusu "ben istisna fırlatmam" demiyorsa güvenli yolu seçer: <b>kopyalar</b>.</details>

## Tuzak
Taşınan nesneyi (`a`) sonradan kullanmak yasal ama içeriği "geçerli ama belirsiz". Yalnızca ona
yeni bir değer atayabilir ya da yok edebilirsin. Okumaya güvenme (testteki `a.boyut() == 0`
kontrolü yalnızca `std::vector`'ün taşıma kurucusu bunu garanti ettiği için var).

## Zorlu ek (~15 dk)
`void kaydet(Kare k)` (değerle alan) ve `void kaydet(const Kare& k)` (referansla alan) iki ayrı
fonksiyon yaz (farklı adlarla). Her biri parametreyi kendi içindeki bir `std::vector<Kare>`'ye
eklesin. `kaydet(kare_uret(...))` ve `kaydet(mevcut_kare)` çağrılarında kaç kopya ve kaç taşıma
olduğunu önce **tahmin et**, sonra sayaçlarla ölç. "Parametreyi değerle al, içeride taşı" deyiminin
(sink parameter) neden işe yaradığını açıkla.

## Sesli anlat
> "Sol değer (lvalue) ve sağ değer (rvalue) nedir? `std::move` gerçekte ne yapar? Taşıma kurucusu
> neden `noexcept` olmalı? RVO nedir, `return std::move(x)` neden çoğu zaman kötüdür?"

## Bu işte nerede karşına çıkar
Kamera iş parçacığından işleme iş parçacığına kare aktarırken (Ödev 23) kareler kuyruğa **taşınır**.
`cv::Mat` ise farklı: kopyalaması zaten ucuzdur, çünkü referans sayımlıdır (aynı belleği paylaşır).
Derin kopya için `.clone()` gerekir. Bunu karıştırmak takip kodunda "kare neden bozuldu" hatalarına yol açar.
