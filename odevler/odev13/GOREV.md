# Ödev 13 · Eigen: işte kullanılan matris kütüphanesi

**Süre:** ~45 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 13`

## Bugünün fikri
Dün yazdığın `Mat<R, C>`'nin endüstriyel hâli Eigen. Yalnız başlık dosyalarından oluşur (kurulum yok,
`ucuncu/eigen` altında). `iha-takip`, `stereo-3d-mot`, ROS, OpenCV'nin bir kısmı Eigen kullanır.

```cpp
#include <Eigen/Dense>

Eigen::Matrix4d F = Eigen::Matrix4d::Identity();   // sabit boyut: Matrix<double, 4, 4>
Eigen::Vector2d z(3.0, 4.0);                        // 2×1
Eigen::MatrixXd M(100, 3);                          // dinamik boyut (öbekte)

F(0, 2) = 0.1;                      // dünkü operator() ile aynı
Eigen::Matrix2d A;
A << 4, 1,                          // "virgül ilklendirme": satır satır doldurur
     1, 3;
auto t = F.transpose();             // Fᵀ (dikkat: auto, aşağıdaki tuzağa bak)
double n = z.norm();                // 5
Eigen::Vector2d ort = M.colwise().mean().head<2>();  // sütun ortalamaları
```

**Ters alma yerine çözme.** `A⁻¹ b` gerektiğinde `A.inverse() * b` yazılmaz. `A.ldlt().solve(b)`
yazılır. Daha hızlıdır ve sayısal olarak daha kararlıdır. `ldlt`, A simetrik ve pozitif (yarı) tanımlı
olduğunda kullanılır. Kovaryans matrisleri (P, S, R) tam böyledir. Genel kare matris için
`A.partialPivLu().solve(b)` kullanılır.

## Görev
`cozum.cpp`'de dört fonksiyon:
1. `sabit_hiz_F(dt)`: durum `[x, y, vx, vy]` için 4×4 geçiş matrisi. `x' = x + vx·dt` vb.
   (Ödev 15'te bunu kullanacaksın.)
2. `ornek_kovaryans(noktalar)`: 2B noktaların örnek kovaryansı: `Σ (p − m)(p − m)ᵀ / (n − 1)`.
   2'den az nokta varsa `std::invalid_argument`.
3. `coz_spd(A, b)`: `A x = b`'yi `ldlt` ile çöz.
4. `satir_merkezle(M)`: dinamik boyutlu M'nin her satırından o satırın ortalamasını çıkar.

## İpuçları
<details><summary>İpucu 1</summary><code>Eigen::Matrix4d F = Eigen::Matrix4d::Identity();</code> sonra iki elemanı <code>dt</code> yap. Ya da virgül ilklendirmeyle 16 sayıyı yaz.</details>
<details><summary>İpucu 2</summary>Kovaryans: önce ortalama <code>m</code> (<code>Eigen::Vector2d::Zero()</code>'dan başlayıp topla, böl). Sonra <code>Eigen::Vector2d d = p - m; C += d * d.transpose();</code> (2×1 · 1×2 = 2×2).</details>
<details><summary>İpucu 3</summary>Satır ortalaması: <code>M.rowwise().mean()</code> bir sütun vektörü verir. <code>M.colwise() -= ...</code> onu her sütundan çıkarır.</details>

## Tuzak: `auto` ve ifade şablonları
Eigen'de `A * B` hemen hesaplanmaz. "Şunu hesaplayacağım" diyen hafif bir **ifade nesnesi** döner.
Hesap, sonucu bir `Matrix`'e atadığında yapılır. `auto` ile tutarsan hesaplanmamış ifadeyi tutarsın.
İfade geçici bir nesneye bağlıysa, o nesne ölünce **sarkan referans** olur:

```cpp
auto x = (A + B).transpose();         // (A + B) geçici → satır bitince ölür
Eigen::Matrix2d y = x;                // tanımsız davranış!
Eigen::Matrix2d dogru = (A + B).transpose();   // hemen hesaplanır, güvenli
```

Kural: Eigen sonucunu tutarken **türünü açık yaz** ya da `.eval()` ekle.

Bir de **örtüşme** (aliasing): `A = A.transpose();` yanlış sonuç verir (yazarken okuyor). Bunun yerine
`A.transposeInPlace();` kullan.

## Zorlu ek (~20 dk)
1. `coz_spd`'yi `A.inverse() * b` ile de yaz. 1000 kez çalıştırıp ikisinin süresini `std::chrono` ile ölç
   (2×2'de fark küçük. 50×50 rastgele SPD matrisle dene: `M * M.transpose() + I`).
2. Yukarıdaki `auto` tuzağını bir dosyada gerçekten çalıştır. Debug'da ne oluyor, Release'te ne oluyor?

## Sesli anlat
> "`Matrix4d` ile `MatrixXd` farkı ne? Neden `inverse()` yerine `ldlt().solve()`? Eigen'de `auto` neden
> tehlikeli?"

## Bu işte nerede karşına çıkar
Kalman'ın kazancı `K = P Hᵀ S⁻¹`. Bunu gerçek kodda `S.ldlt().solve(...)` ile yazarsın. Mülakatta
"S'nin tersini nasıl alırsın?" sorusuna cevabın bu olmalı.
