# Ödev 07 · RAII, unique_ptr ve virtual: dedektör arayüzü

**Süre:** ~40 dk · **Dokunacağın dosyalar:** `cozum.cpp` (+ `cozum.hpp`'de tek kelime) · **Çalıştır:** `.\kontrol.ps1 07`

## Bugünün fikri
**RAII:** kaynağı (bellek, dosya, kilit, GPU tamponu) bir nesnenin kurucusunda al, yıkıcısında bırak.
Nesne kapsamdan çıkınca kaynak **kendiliğinden** bırakılır, araya istisna girse bile. Önceki ödevdeki
`HamTampon`'un bütün derdini `std::unique_ptr` çözer:

```cpp
auto p = std::make_unique<EsikDedektoru>(4);  // delete yazmak yok
auto q = p;              // DERLENMEZ: unique_ptr kopyalanamaz (tek sahip)
auto q = std::move(p);   // sahiplik devri: artık p boş, q sahip
```

**virtual ve çok biçimlilik:** taban sınıf (`Dedektor`) bir arayüz tanımlar, türemiş sınıflar
(`EsikDedektoru`, `TepeDedektoru`) onu doldurur. `Dedektor*` üzerinden çağrılan `tespit()`, nesnenin
gerçek türünün fonksiyonunu çalıştırır. `= 0` "saf sanal" demektir: taban sınıftan nesne yaratılamaz.

## Görev
1. İki dedektörün `ad()` ve `tespit()` fonksiyonlarını yaz (davranışları `cozum.hpp`'de).
2. `dedektor_olustur`: fabrika fonksiyonu. Türe göre doğru dedektörü `std::make_unique` ile döndür.
3. `toplam_tespit`: listedeki her dedektörü çalıştır, bulunan aralıkları say.
4. **"sanal yıkıcı" testi kırmızı kalacak.** `cozum.hpp`'deki `Dedektor` sınıfında tek bir kelime
   eksik. Bul ve ekle.

## İpuçları
<details><summary>İpucu 1</summary>Eşik dedektörü: bir <code>bas = -1</code> değişkeni tut. Eşik üstüne girince başlangıcı kaydet, eşik altına düşünce aralığı kapat. <b>Döngü bitince</b> açık kalan aralığı da kapat.</details>
<details><summary>İpucu 2</summary>Tepe dedektörü: <code>i &gt; 0</code> ise sol komşuya, <code>i + 1 &lt; n</code> ise sağ komşuya bak. Karşılaştırmada <code>std::size_t</code> ile <code>int</code>'i karıştırma.</details>
<details><summary>İpucu 3</summary><code>const auto&amp; d : dedektorler</code> ile gez; <code>d-&gt;tespit(satir).size()</code>. unique_ptr'ı kopyalayarak gezmeye çalışırsan derleyici sana neden izin vermediğini söyler. Hata mesajını oku.</details>
<details><summary>İpucu 4 (sanal yıkıcı)</summary>Taban sınıf işaretçisiyle silinen bir nesnenin türemiş sınıf yıkıcısının çağrılması için taban sınıfın yıkıcısı ... olmalı.</details>

## Tuzak
Sanal olmayan yıkıcıyla taban sınıf işaretçisi üzerinden silmek **tanımsız davranıştır**. Çoğu zaman
yalnızca türemiş sınıfın yıkıcısı sessizce atlanır ve onun tuttuğu kaynak (GPU belleği, dosya) sızar.
Derleme çıktısına bak: MSVC bunu `warning C5205` ile zaten söylüyor. **Uyarıları okumak da bu işin
parçası.** Ödev bitince `.\kontrol.ps1 07` çıktısında hiç `warning C` kalmamalı.

## Zorlu ek (~15 dk)
Üçüncü bir dedektör ekle: `GenislikDedektoru`. Eşik dedektörünün bulduğu aralıklardan yalnız
uzunluğu en az `min_genislik` olanları döndürsün (tek piksellik gürültüyü elesin). Kod tekrarı
olmasın: içeride bir `EsikDedektoru` tutabilirsin (kalıtım değil, **içerme**, composition). Fabrikaya
`"genislik"` türünü ekle ve 3 kontrol yaz. Sonra düşün: kalıtım mı içerme mi, neden?

## Sesli anlat
> "Sanal fonksiyon nasıl çalışır (vtable)? Taban sınıfın yıkıcısı neden sanal olmalı? unique_ptr ile
> shared_ptr farkı ne, ne zaman hangisi? RAII nedir, bir örnek ver."

## Bu işte nerede karşına çıkar
`iha-takip`'te dedektör bir TensorRT motoru, testte ise sahte bir dedektör olabilir. İkisi aynı
arayüzün arkasındaysa takip kodu hangisiyle çalıştığını bilmez. Testi kolaylaştıran şey bu.
