# Ödev 12 · template<int R, int C>: boyutu derleyici bilen matris

**Süre:** ~45 dk · **Dokunacağın dosya:** `cozum.hpp` (bu kez!) ve `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 12`

## Bugünün fikri
Ödev 11'deki `Matris`'te `(2×3) · (2×3)` yazınca hata **program çalışırken** çıkıyordu. Kalman'da
boyutlar baştan belli: durum 4×1, F 4×4, H 2×4. Boyutu türün bir parçası yaparsak yanlış çarpım
**hiç derlenmez**. Hata, programı uçağa yüklemeden önce yakalanır.

```cpp
template <int R, int C>
struct Mat { std::array<double, R * C> v{}; ... };

Mat<4, 4> F;  Mat<2, 4> H;
auto x = F * H;   // DERLEME HATASI: (4×4)·(2×4), iç boyutlar 4 ≠ 2
```

`R` ve `C` tür değil **değer** olan şablon parametreleri (non-type template parameter). `Mat<2,3>`
ile `Mat<3,2>` derleyicinin gözünde iki ayrı tür.

İki güzel yan etkisi var:
- `std::array` kullandığımız için bellek nesnenin içinde: `sizeof(Mat<3,3>) == 9 * sizeof(double)`,
  öbekte (heap) ayırma yok. Gerçek zamanlı döngüde bu önemli.
- Döngü sınırları derlemede bilindiği için derleyici döngüleri açabilir (unroll).

**Şablonlar başlık dosyasında tanımlanır.** Derleyici `Mat<4,2>`'yi kullanıldığı yerde, gövdeyi
görerek üretir. Gövde başka bir .cpp'de olsaydı göremezdi ve bağlayıcı "çözülemeyen sembol" derdi.
Bu yüzden bugün kodun çoğunu `cozum.hpp`'ye yazıyorsun.

## Görev
`cozum.hpp`'de:
1. `birim()`: kare matris için birim. `static_assert` hazır, kare olmayanda derleme hatası verir.
2. `transpoz()`: `Mat<R, C>` → `Mat<C, R>`. Dönüş türüne dikkat.
3. `operator+`: aynı boyuttaki iki matris. Boyut kontrolü yazmana gerek yok, neden?
4. `operator*`: `Mat<R, K> · Mat<K, C> → Mat<R, C>`. İmza hazır, gövdeyi yaz.

`cozum.cpp`'de:
5. `donme(aci)`: 2B dönme matrisi `[[cos, -sin], [sin, cos]]`. (Şablon olmayan sıradan fonksiyon,
   o yüzden .cpp'de.)

## İpuçları
<details><summary>İpucu 1</summary>Gövde Ödev 11'dekiyle neredeyse aynı. Fark: sınırlar artık <code>R</code>, <code>C</code>, <code>K</code> sabitleri. <code>for (int i = 0; i &lt; R; ++i)</code></details>
<details><summary>İpucu 2</summary>Sınıfın içinde <code>Mat</code> yazmak <code>Mat&lt;R, C&gt;</code> demek. Transpozda dönüş türü <code>Mat&lt;C, R&gt;</code>; onu açıkça yazmalısın.</details>
<details><summary>İpucu 3</summary><code>Mat&lt;R, C&gt; s{};</code> sıfırlarla başlar (<code>v{}</code> sayesinde).</details>

## Tuzak
Testlerin biri "yanlış boyutlu çarpım derlenebiliyor mu?" diye **derleme zamanında** soruyor
(`carpilabilir`). İmzayı değiştirip `operator*`'ı her iki matrisi kabul eder hâle getirirsen kırmızı olur.

## Zorlu ek (~20 dk)
1. `test.cpp`'nin sonuna geçici olarak `auto bozuk = Mat<2,3>{} * Mat<2,3>{};` yaz, derle, **hata
   mesajını oku**, sonra sil. Şablon hata mesajları uzundur; ilk "error" satırını bulmayı öğren.
2. `Mat<1,1>`'i `double`'a çeviren bir `operator double() const` ekle (yalnız 1×1'de derlensin:
   `static_assert`). Kalman'da `yᵀ S⁻¹ y` sonucu 1×1 çıkar, işe yarar.
3. Ödev 11'deki dinamik `Matris` ile bunu karşılaştır: hangisini ne zaman seçersin?

## Sesli anlat
> "Bir şablonu neden başlık dosyasına yazarız? `Mat<4,4> * Mat<2,4>` neden derlenmez? `std::array`
> mı `std::vector` mı, gerçek zamanlı bir takip döngüsünde hangisi, neden?"

## Bu işte nerede karşına çıkar
Eigen tam olarak bunu yapıyor: `Eigen::Matrix<double, 4, 4>` (kısaca `Matrix4d`) sabit boyutlu,
nesnenin içinde duran bir matris. Yarın onu kullanacaksın. `iha-takip`'teki Kalman da böyle.
