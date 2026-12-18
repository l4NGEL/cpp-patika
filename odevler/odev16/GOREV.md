# Ödev 16 · Mahalanobis kapılama: "bu tespit bu ize ait olabilir mi?"

**Süre:** ~40 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 16`

## Bugünün fikri
Kalman bir sonraki konumu tahmin etti ve bir sürü tespit geldi. Hangisi bu hedefin? En yakın olanı
seçmek akla gelir. Ama "yakın"ı neye göre ölçeceğiz?

Dün güncellemede iki şey hesapladın:
- **y = z − H x**: yenilik (ölçüm ile tahmin arasındaki fark, 2×1)
- **S = H P Hᵀ + R**: yeniliğin kovaryansı (2×2). "Fark ne kadar büyük çıkabilir, hangi yönde?"

**Mahalanobis uzaklığı** farkı bu belirsizliğe böler:

```
d² = yᵀ S⁻¹ y          (S⁻¹ y'yi ldlt ile çöz, Ödev 13)
```

- S büyükse (belirsizlik çok) aynı fark "küçük" sayılır.
- Hedef sağa hızlı gidiyorsa S yatayda uzun bir elipstir: sağdaki 10 piksel normaldir, yukarıdaki
  10 piksel şüphelidir. Öklid uzaklığı ikisini aynı sayar. Mahalanobis farkı görür.

**Kapı (gate):** d², 2 serbestlik dereceli ki-kare dağılımına uyar. "Doğru tespitlerin %99'u bu eşiğin
içinde kalır" eşiği **9,21**, %95 için **5,99**. Eşiğin dışındaki tespit bu ize atanmaz.

```
S = [4 0]    y = (2, 0) → d² = 2²/4 = 1     (yatayda belirsizlik büyük: sorun değil)
    [0 1]    y = (0, 2) → d² = 2²/1 = 4     (dikeyde aynı fark daha şüpheli)
```

## Görev
`cozum.cpp`'de:
1. `mahalanobis2(y, S)`: d² = yᵀ S⁻¹ y. `inverse()` kullanma.
2. `kapida_mi(z, tahmin, S, esik)`: y = z − tahmin; d² ≤ esik mi?
3. `en_iyi_olcum(olcumler, tahmin, S, esik)`: kapının içindeki ölçümlerden d²'si en küçük olanın
   indeksi; kapıda hiç ölçüm yoksa `-1`.

## İpuçları
<details><summary>İpucu 1</summary><code>Eigen::Vector2d u = S.ldlt().solve(y);</code> u = S⁻¹ y olur. Sonra <code>y.dot(u)</code> = yᵀ S⁻¹ y.</details>
<details><summary>İpucu 2</summary><code>en_iyi_olcum</code>: en iyi indeksi -1, en iyi d²'yi <code>std::numeric_limits&lt;double&gt;::infinity()</code> ile başlat. Her ölçümde önce kapıya, sonra en iyiye bak.</details>
<details><summary>İpucu 3</summary>S'yi her ölçüm için yeniden ayrıştırmak gereksiz. <code>Eigen::LDLT&lt;Eigen::Matrix2d&gt; ayr(S);</code> bir kez kurup <code>ayr.solve(y)</code> ile hepsine kullanabilirsin (Zorlu ek).</details>

## Tuzak
Testlerden biri **Öklid'e göre daha yakın olan ölçümün kapı dışında kaldığı** bir senaryo. Önce iki
ölçümün Öklid uzaklığını kâğıtta hesapla, sonra d²'yi. Farkı görmek bu ödevin asıl kazancı.

## Zorlu ek (~15 dk)
1. Kapı eşiğini %99 (9,21) yerine %95 (5,99) yap. Hangi test değişir? Kapı daralınca ne kazanırsın,
   ne kaybedersin? (Yanlış eşleşme ↔ manevrada izi kaybetme)
2. `en_iyi_olcum`'u LDLT'yi bir kez kurarak yeniden yaz.

## Sesli anlat
> "Mahalanobis uzaklığını tahtaya yaz. Öklid'den farkı ne, bir çizimle göster. 9,21 sayısı nereden geliyor?
> Kapı çok dar olursa ne olur, çok geniş olursa ne olur?"

## Bu işte nerede karşına çıkar
`iha-takip`'teki takipçi eşleştirmeden önce bu kapıyı uyguluyor. Mülakattaki "Kalman matrisleri"
sorusunun devamı genelde "peki S'yi ne için kullanırsın?" olur. Cevap: K'yı hesaplamak ve kapılamak.
