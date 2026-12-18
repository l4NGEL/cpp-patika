# Ödev 18 · Eşleştirme: hangi tespit hangi ize?

**Süre:** ~45 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 18`

## Bugünün fikri
Her karede elimizde izlerin **tahmin edilen** kutuları ve dedektörün yeni tespitleri var. Bunları
eşlemek bir **atama problemi**:

1. **Maliyet (benzerlik) matrisi kur:** satırlar izler, sütunlar tespitler, hücre IoU.
2. **Eşle:** her iz en fazla bir tespit, her tespit en fazla bir iz alır. IoU'su eşiğin altındaki
   çiftler eşlenmez.
3. **Artanları ayır:** eşleşmeyen izler "kaçırdı" (Ödev 17), eşleşmeyen tespitler yeni iz olur.

```
              tespit 0   tespit 1   tespit 2
    iz 0  [     0.10       0.75       0.00  ]
    iz 1  [     0.82       0.60       0.00  ]          → çiftler: (1,0) (0,1)
                                                        → eşleşmeyen tespit: 2 (yeni iz)
```

**Açgözlü (greedy) eşleştirme:** matristeki **en büyük** değeri seç, o satırı ve sütunu kapat,
kalanlarda tekrarla. En büyük değer eşiğin altına düşünce dur.

Bu her zaman en iyi toplamı vermez. En iyiyi **Macar algoritması** (Hungarian, O(n³)) bulur:

```
          t0    t1
    iz0 [ 0.90  0.80 ]     açgözlü: (iz0,t0)=0.90, sonra iz1 yalnız t1 → 0.10 (eşik altı)
    iz1 [ 0.85  0.10 ]     Macar:   (iz0,t1)=0.80 + (iz1,t0)=0.85 = 1.65
```

Pratikte hedefler birbirinden uzaksa ikisi aynı sonucu verir; açgözlü daha basit ve hızlıdır.
ByteTrack ve SORT Macar algoritması kullanır. Testler açgözlü davranışı bekliyor.

## Görev
`cozum.cpp`'de:
1. `iou_matrisi(izler, tespitler)`: izler.size() × tespitler.size() boyutunda.
2. `acgozlu(M, min_iou)`: matristen eşleştirme. `ciftler` iz indeksine göre sıralı. `esiz_izler` ve
   `esiz_tespitler` küçükten büyüğe.
3. `eslestir(izler, tespitler, min_iou)`: ikisini birleştir (tek satır).

## İpuçları
<details><summary>İpucu 1</summary>İki <code>std::vector&lt;bool&gt;</code> tut: <code>iz_kullanildi</code>, <code>tespit_kullanildi</code>. Döngü: kullanılmamış hücreler arasında en büyüğü bul; eşikten küçükse <code>break</code>; değilse çifti ekle, ikisini kullanıldı yap.</details>
<details><summary>İpucu 2</summary>Bu yol O(min(n,m)·n·m). Alternatif: bütün (değer, i, j) üçlülerini bir vector'e koy, değere göre azalan sırala, sırayla dolaş. Hangisi daha hızlı?</details>
<details><summary>İpucu 3</summary>Boş girdiler: hiç iz yoksa bütün tespitler eşleşmez (ve tersi). Matris 0 satırlı olabilir; <code>M[0].size()</code>'a dikkat!</details>

## Tuzak
- "Her iz sırayla en iyi tespitini alsın" yazmak (satır satır açgözlü) **global** açgözlüden farklıdır.
  İlk iz, ikinci izin çok daha iyi eşleşeceği tespiti kapabilir. Testlerde bu durum var.
- `M` boşken `M[0]` tanımsız davranış.
- IoU eşiğe **eşitse** eşleşir (`>=`).

## Zorlu ek (~20 dk)
1. Yukarıdaki 2×2 örnekte Macar algoritmasının sonucunu elle bul. Küçük matrisler için **kaba kuvvet**
   en iyi atama yaz (`std::next_permutation` ile bütün eşleştirmeleri dene) ve açgözlüyle karşılaştır.
2. IoU yerine merkez uzaklığı kullansaydın ne değişirdi? Küçük, hızlı drone'larda hangisi daha iyi?

## Sesli anlat
> "Takipte eşleştirme problemini anlat. Maliyet matrisi nedir? Açgözlü ile Macar algoritmasının farkı,
> açgözlünün başarısız olduğu bir örnek ver. Eşleşmeyen tespit ve eşleşmeyen iz ne olur?"

## Bu işte nerede karşına çıkar
`iha-takip`'teki ByteTrack önce yüksek güvenli tespitleri, sonra düşük güvenlileri eşleştirir. Her
aşama bu ödevdeki adımlar: matris, eşleştir, artanları ayır.

> Not: Ödev 19'un yardımcı başlığında bu fonksiyonun çalışan bir sürümü var. Önce kendininkini bitir.
