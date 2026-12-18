# Ödev 11 · Matris: operatör aşırı yükleme

**Süre:** ~45 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 11`

## Bugünün fikri
Kalman'ın her satırı bir matris işlemi: `x = F * x`, `P = F * P * Fᵀ + Q`. Bunu tahtada rahat
yazabilmek için önce kendi matrisini yazacaksın. Yarın Eigen'e geçtiğinde neyin arkasında ne
olduğunu bileceksin.

C++'ta `+`, `*`, `()` gibi işleçleri kendi türün için tanımlayabilirsin. Buna **operatör aşırı
yükleme** denir. Kodun matematik gibi okunur:

```cpp
Matris C = A * B + Q;   // operator*(A, B), sonra operator+(..., Q)
double d = C(1, 2);     // C.operator()(1, 2): 1. satır, 2. sütun
```

Matris çarpımının kuralı: **(R×K) · (K×C) = (R×C)**. İç boyutlar (K) tutmalı, sonuç dış
boyutlarda olur. Sonucun `(i, j)` elemanı, A'nın i. satırı ile B'nin j. sütununun nokta çarpımıdır:

```
C(i, j) = Σ_k  A(i, k) * B(k, j)      → üç iç içe döngü: i, j, k
```

Veri, Ödev 04'teki görüntü gibi **tek bir vector'de, satır-öncelikli** duruyor:
`(i, j)` elemanı `veri_[i * sutun_ + j]`.

## Görev
`cozum.hpp`'deki bildirimleri oku. `cozum.cpp`'de doldur:
1. `operator()(i, j)`: iki sürüm (yazmak için referans, okumak için `const`). Dışarıdaysa
   `std::out_of_range`.
2. `birim(n)`: n×n birim matris (köşegen 1, gerisi 0).
3. `transpoz()`: satırlar sütun olur. 2×3 → 3×2.
4. `operator+`: aynı boyutta değilse `std::invalid_argument`.
5. `operator*` (matris × matris): `a.sutun() != b.satir()` ise `std::invalid_argument`.
6. `operator*` (sayı × matris).

## İpuçları
<details><summary>İpucu 1</summary>İndeks hesabını bir kez yaz: <code>i * sutun_ + j</code>. İki <code>operator()</code> da önce sınırı kontrol etsin. Sınır kontrolünü özel bir yardımcıya (<code>indeks</code>) koyabilirsin, bildirimi hazır.</details>
<details><summary>İpucu 2</summary>Serbest fonksiyonlarda (<code>operator+</code>, <code>operator*</code>) <code>veri_</code>'ye erişemezsin, <code>private</code>. Sorun değil: <code>a(i, j)</code> ile oku, <code>sonuc(i, j) = ...</code> ile yaz.</details>
<details><summary>İpucu 3</summary>Çarpım: <code>Matris sonuc(a.satir(), b.sutun());</code> sıfırla başlar. Sonra <code>for i</code>, <code>for j</code>, <code>for k</code>: <code>sonuc(i, j) += a(i, k) * b(k, j);</code></details>

## Tuzak
`const Matris&` üzerinden `m(0, 0)` okumak, yalnız `const` sürümü varsa çalışır. Testlerde
`const` nesneyle okuyan satırlar var. Unutursan derleme hatası alırsın; hata mesajını oku.

## Zorlu ek (~20 dk)
1. `Matris& operator+=(const Matris& b)` üye fonksiyonunu yaz, sonra `operator+`'yı onun üzerinden
   yeniden yaz (`Matris sonuc = a; sonuc += b; return sonuc;`). Neden `+=` üye, `+` serbest?
2. `std::ostream& operator<<(std::ostream&, const Matris&)` yaz, matrisi satır satır bassın.
3. Çarpımı ölç: 200×200 iki matrisi çarp. Döngü sırasını `i, k, j` yapınca ne değişiyor? (Kart 02'deki
   önbellek sorusunu hatırla.)

## Sesli anlat
> "(2×3) ile (3×4) çarpılırsa sonuç kaç×kaç? (2×3) ile (2×3) neden çarpılamaz? `operator()` neden iki
> kez yazılır? `operator*` neden sınıfın üyesi değil de serbest fonksiyon?"

## Bu işte nerede karşına çıkar
Mülakatta "Kalman'ın P güncellemesini yaz" dendiğinde `F * P * F.transpose() + Q` yazacaksın. Kaç×kaç
olduklarını bu ödevin kuralıyla kontrol edeceksin: (4×4)(4×4)(4×4) + (4×4).
