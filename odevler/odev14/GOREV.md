# Ödev 14 · 1B Kalman: matrissiz, sadece sayılarla

**Süre:** ~45 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 14`

## Bugünün fikri
Kalman'ı matrislerle öğrenmeye çalışınca ağaçlardan ormanı görmek zorlaşır. Önce **tek sayıyla**
yap. Matris sürümü (Ödev 15) bunun birebir aynısı. Sadece bölmeler matris tersine, çarpmalar matris
çarpımına dönüşür.

Bir hedefin konumunu tahmin ediyoruz. Elimizde iki şey var:
- **x**: şu anki tahminimiz.
- **P**: bu tahmine ne kadar güvenmediğimiz (varyans). Büyük P = "emin değilim".

İki sabitimiz var:
- **Q** (süreç gürültüsü): bir adımda hedef ne kadar beklenmedik oynayabilir?
- **R** (ölçüm gürültüsü): sensör ne kadar gürültülü?

Döngü hep iki adım:

```
TAHMİN   (zaman geçti, ölçüm yok)        GÜNCELLEME  (ölçüm z geldi)
  x = x          (model: yerinde durur)     K = P / (P + R)      ← kazanç, 0 ile 1 arası
  P = P + Q      (belirsizlik büyür)        x = x + K (z − x)    ← tahmini ölçüme doğru çek
                                            P = (1 − K) P        ← belirsizlik küçülür
```

**K'yı anlamak her şeydir.** K, "ölçüme ne kadar inanayım?" oranıdır:
- P ≫ R (tahminime hiç güvenmiyorum, sensör iyi) → K ≈ 1 → x ≈ z
- P ≪ R (tahminim iyi, sensör kötü) → K ≈ 0 → x pek değişmez
- `z − x` farkına **yenilik** (innovation) denir: ölçüm beklentimizden ne kadar sapıyor.

## Görev
`cozum.cpp`'de:
1. `Kalman1B::tahmin()`
2. `Kalman1B::guncelle(z)`: güncellemeyi yap, kullandığın K'yı döndür.
3. `filtrele(kf, olcumler)`: her ölçüm için önce `tahmin`, sonra `guncelle`. Her adımdan sonraki
   `x`'i bir vector'e ekle ve döndür.

## İpuçları
<details><summary>İpucu 1</summary>Üye fonksiyonun içinde <code>x</code>, <code>P</code>, <code>Q</code>, <code>R</code> doğrudan kullanılabilir. Struct'ın kendi üyeleri bunlar.</details>
<details><summary>İpucu 2</summary><code>guncelle</code>'de sıra önemli: K'yı ESKİ P ile hesapla, sonra x'i, en son P'yi güncelle.</details>
<details><summary>İpucu 3</summary><code>filtrele</code> <code>kf</code>'yi değerle alıyor. Yani kendi kopyası üzerinde çalışır, çağıranın filtresi değişmez.</details>

## Tuzak
Testlerden biri Q = 1, R = 1 ile 50 adım sonra P'nin **0,618**'e oturduğunu kontrol ediyor. (Evet, altın
oran.) Kararlı durumda P her adımda aynı kalır. Kâğıtta `P = (P+Q)·R / (P+Q+R)` denkleminden bulabilirsin.
Bunu bulabilirsen Q ve R'nin dengesini anlamışsın demektir.

## Zorlu ek (~20 dk)
1. Sabit **hız** modeli için 1B Kalman'ı elle, 2 durumla (konum, hız) yaz. 2×2 matrisleri Ödev 12'deki
   `Mat<2,2>` ile kur. Bu, yarınki ödevin küçük provası.
2. Q'yu 0 yap ve gerçek değer yolun ortasında aniden 10'dan 20'ye sıçrasın. Filtre ne kadar sürede
   yetişiyor? Q'yu büyütünce ne oluyor? Sonucu bir cümleyle yaz.

## Sesli anlat
> "Kalman kazancı nedir, 0'a ve 1'e yaklaştığında ne olur? Q'yu büyütürsem filtre nasıl davranır, R'yi
> büyütürsem? Tahmin adımında P neden büyür, güncellemede neden küçülür?"

## Bu işte nerede karşına çıkar
Mülakatta takıldığın soru buydu. 2B'deki F, H, Q, R, K'nın her biri buradaki tek bir sayının matris
hâli. Tahtada önce bu 1B sürümü yazıp sonra "matris hâlinde de aynısı" demek çok güçlü bir anlatım.
