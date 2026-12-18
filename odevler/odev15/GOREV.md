# Ödev 15 · 2B sabit hız Kalman: F, P, Q, H, R, K

**Süre:** ~60 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 15`

## Bugünün fikri
Mülakatta sorulan buydu. Dünkü 1B filtrenin her sayısı burada bir matris oluyor:

| 1B (Ödev 14) | 2B sabit hız | Boyut | Ne |
|---|---|---|---|
| x | **x** = [x, y, vx, vy]ᵀ | 4×1 | durum: konum **ve hız** |
| P | **P** | 4×4 | durumun kovaryansı (belirsizlik) |
| (yerinde dur) | **F** | 4×4 | geçiş: x' = x + vx·dt |
| Q | **Q** | 4×4 | süreç gürültüsü (beklenmedik ivme) |
| (x'i ölç) | **H** | 2×4 | ölçüm: durumdan yalnız (x, y)'yi seçer |
| R | **R** | 2×2 | ölçüm gürültüsü |
| P + R | **S** = H P Hᵀ + R | 2×2 | yeniliğin kovaryansı |
| P / (P+R) | **K** = P Hᵀ S⁻¹ | 4×2 | kazanç |

```
TAHMİN                          GÜNCELLEME (ölçüm z: 2×1)
  x = F x                         y = z − H x               (yenilik, 2×1)
  P = F P Fᵀ + Q                  S = H P Hᵀ + R
                                  K = P Hᵀ S⁻¹              (S⁻¹: ldlt ile, Ödev 13)
                                  x = x + K y
                                  P = (I − K H) P (I − K H)ᵀ + K R Kᵀ     (Joseph formu)
```

**Hızı hiç ölçmüyoruz, peki nasıl öğreniliyor?** F, konum ile hızı birbirine bağlar. Tahmin adımı
P'de konum–hız **çapraz kovaryansını** (P(0,2) gibi) doldurur. Güncellemede konum hatası, bu çapraz
terim üzerinden K'nın hız satırlarına geçer. "Konumum beklediğimden ileride çıktı, demek ki hızım
sandığımdan büyük."

**Q nereden geliyor?** Model "her adımda bilinmeyen, σₐ standart sapmalı sabit bir ivme var" der.
Bir eksen için ivme konumu `a·dt²/2`, hızı `a·dt` kadar değiştirir. Bundan:

```
        konum          hız
konum  [ dt⁴/4 ,  dt³/2 ]
hız    [ dt³/2 ,  dt²   ]  × σₐ²       (x ve y eksenleri için aynı blok, ikisi birbirinden bağımsız)
```

**Joseph formu neden?** Kısa form `P = (I − KH) P` matematikte aynı sonucu verir. Ama sayısal
yuvarlamayla P simetrikliğini ve pozitifliğini kaybedebilir, filtre zamanla patlar. Joseph formu
iki tarafı simetrik çarptığı için bunu korur. `iha-takip`'teki filtre de bunu kullanıyor.

## Görev
`cozum.cpp`'de `SabitHizKalman`'ın dört metodu:
1. **Kurucu:** `F`, `Q`, `H`, `R`'yi kur. (Durum `[x, y, vx, vy]`.)
2. `baslat(z, hiz_sigma)`: x = [zₓ, zᵧ, 0, 0]. P köşegen: konum için R'nin varyansı, hız için
   `hiz_sigma²` (hızı bilmiyoruz, büyük bir belirsizlik).
3. `tahmin()`
4. `guncelle(z)`: K'yı `son_K_`'ya da yaz (test bakıyor).

## İpuçları
<details><summary>İpucu 1</summary>F'yi Ödev 13'teki <code>sabit_hiz_F</code> gibi kur. H: <code>H_.setZero(); H_(0,0) = 1; H_(1,1) = 1;</code> R: <code>Eigen::Matrix2d::Identity() * olcum_sigma * olcum_sigma</code>.</details>
<details><summary>İpucu 2</summary>Q'da dört eleman eksen başına: (x,x), (x,vx), (vx,x), (vx,vx). y için aynısı (1,1), (1,3), (3,1), (3,3). Hepsi σₐ² ile çarpılır.</details>
<details><summary>İpucu 3</summary>K: <code>Eigen::Matrix&lt;double, 4, 2&gt; K = (S.ldlt().solve(H_ * P_)).transpose();</code> Neden? K = P Hᵀ S⁻¹ ⇒ Kᵀ = S⁻¹ H P (P ve S simetrik). Ya da önce <code>P_ * H_.transpose()</code>, sonra S⁻¹ ile sağdan çarp. İkisini de dene.</details>
<details><summary>İpucu 4</summary>Joseph: <code>Eigen::Matrix4d I_KH = Eigen::Matrix4d::Identity() - K * H_;</code> sonra <code>P_ = I_KH * P_ * I_KH.transpose() + K * R_ * K.transpose();</code></details>

## Tuzak
- Testlerde `dt = 1`, `σₐ = 0`, `σ = 1`, `hiz_sigma = 10` ile **elle hesaplanmış** bir adım var: tahmin
  sonrası `P(0,0) = 1 + 100 = 101`, `P(0,2) = 100`. Neden 101? Konum belirsizliğine hız belirsizliği
  `dt²` ile eklendi. Bunu tahtada açıklayabilmelisin.
- Eigen'de `auto` kullanma (Ödev 13). Türleri açık yaz.

## Zorlu ek (~25 dk)
1. Kısa formu (`P = (I − KH) P`) ayrı bir metotla dene. 10 000 adımdan sonra `(P − Pᵀ).norm()`'u iki
   formda karşılaştır.
2. Ödev 16'nın önizlemesi: `guncelle`'den önce `y`'nin Mahalanobis karesini (`yᵀ S⁻¹ y`) hesaplayan
   bir `double mahalanobis2(const Olcum& z) const` yaz. Uzak bir ölçümde büyük, yakında küçük çıkmalı.

## Sesli anlat (en önemlisi bu)
> Boş kâğıda, koda bakmadan: durum vektörü, F, H, Q, R, P ve K'yı **boyutlarıyla** yaz. Tahmin ve
> güncelleme denklemlerini yaz. "Hızı ölçmüyoruz, nasıl öğreniliyor?" sorusunu cevapla. 10 dakikada
> bitirebiliyorsan mülakattaki soru artık senin.

## Bu işte nerede karşına çıkar
`iha-takip/cpp/src/kalman.cpp` bunun 8 durumlu (kutunun merkezi, boyutu ve hızları) hâli. Bu ödevden
sonra o dosyayı aç ve her satırını açıklayabildiğini kontrol et.
