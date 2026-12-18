# Ödev 22 · thread ve mutex: veri yarışı ve kilitlenme

**Süre:** ~50 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 22`

## Bugünün fikri
Kamera kare okurken dedektör çalışsın, arayüz çizsin: bunlar ayrı **thread**'ler.

```cpp
std::thread t([&] { is_yap(); });  // hemen çalışmaya başlar
t.join();                          // bitmesini bekle. join etmeden t yok olursa: std::terminate!
```

**Veri yarışı (data race):** iki thread aynı değişkene en az biri yazarak, kilitsiz erişirse davranış
tanımsızdır. `++n` tek işlem gibi görünür ama üç adımdır: oku, artır, yaz. İki thread aynı anda okursa
bir artış kaybolur. Testte 8 thread × 100000 artış var; kilitsiz sayaç genelde 800000'den az çıkar.

**mutex** bir seferde tek thread'in girdiği bölgeyi korur. Elle `lock()`/`unlock()` yerine RAII kullan
(Ödev 07): `std::lock_guard<std::mutex> kilit(m_);` kapsamdan çıkınca, istisna olsa bile, kilidi bırakır.

**Kilitlenme (deadlock):** thread 1 önce a'yı sonra b'yi kilitler; thread 2 önce b'yi sonra a'yı.
İkisi de birer kilit tutup diğerini sonsuza dek bekler. Çözümler:
- İki kilidi tek hamlede al: `std::scoped_lock kilit(a.m_, b.m_);` (C++17, kilitlenmeden kaçınan algoritma)
- Ya da her zaman aynı sırada kilitle (örneğin adresi küçük olan önce).

## Görev
`cozum.cpp`'de:
1. `paralel_topla(v, n)`: v'yi n parçaya böl, her parçayı bir thread toplasın.
2. `Sayac::artir()` ve `deger()`: `lock_guard` ile.
3. `Hesap::bakiye()` ve `transfer(kaynak, hedef, miktar)`: iki kilidi `scoped_lock` ile birlikte al.

Test 20 saniye içinde bitmezse **bekçi** "KİLİTLENDİ" yazıp programı durdurur. Bunu görürsen deadlock var.

## İpuçları
<details><summary>İpucu 1</summary>Parça sınırları: <code>bas = v.size() * k / n</code>, <code>bit = v.size() * (k + 1) / n</code>. Böylece kalan elemanlar da paylaştırılır, n &gt; boyut olsa da çalışır.</details>
<details><summary>İpucu 2</summary><code>std::vector&lt;long long&gt; kismi(n);</code> her thread yalnız <code>kismi[k]</code>'ya yazsın. Thread'leri bir <code>std::vector&lt;std::thread&gt;</code>'de tut, sonra hepsini join et. Lambda'ya <code>k</code>'yı değerle yakala: <code>[&amp;, k]</code>.</details>
<details><summary>İpucu 3</summary><code>transfer</code> bir <code>friend</code> fonksiyon: <code>kaynak.m_</code> ve <code>kaynak.bakiye_</code>'ye doğrudan erişebilir.</details>

## Tuzak
- `[&]` ile döngü değişkeni `k`'yı referansla yakalarsan thread çalıştığında `k` değişmiş olabilir.
- Thread'i join etmeyi unutmak: `std::thread` yıkıcısı `std::terminate` çağırır (C++20'de `std::jthread` kendisi join eder).
- Kilidi gereğinden geniş tutmak: kilitli bölgede uzun iş yaparsan thread'ler sırayla çalışır, paralellik kaybolur.

## Zorlu ek (~20 dk)
1. `transfer`'da `scoped_lock` yerine iki ayrı `lock_guard` (önce kaynak, sonra hedef) kullan ve testi
   çalıştır. Bekçinin yakaladığını gör, sonra geri al.
2. `paralel_topla`'yı `olc_ms` (Ödev 21) ile 1, 2, 4, 8 thread için ölç. Hızlanma neden doğrusal değil?

## Sesli anlat
> "Veri yarışı nedir? ++n neden thread güvenli değil? Deadlock'un dört koşulundan birini söyle ve nasıl
> önlediğini anlat. lock_guard, unique_lock ve scoped_lock'un farkı ne?"

## Bu işte nerede karşına çıkar
Kamera okuma, çıkarım ve arayüz ayrı thread'lerde. Paylaşılan iz listesine iki thread erişiyorsa kilit
gerekir. Kilitlenme ise sahada en zor ayıklanan hatadır: program çökmez, sadece donar.
