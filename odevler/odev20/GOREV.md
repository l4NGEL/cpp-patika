# Ödev 20 · Takibi ölçmek: IDSW, MOTA ve bir parametrenin etkisi

**Süre:** ~45 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 20`

## Bugünün fikri
"Takipçim iyi çalışıyor" bir cümle; "IDSW 3'ten 0'a indi, MOTA 0,70'ten 0,80'e çıktı" bir sonuç.
Mülakatta ikincisini söyleyebilmek için ölçmeyi bilmen gerekiyor.

Her karede gerçek nesneleri (ground truth, **GT**) takipçinin çıktısıyla IoU ≥ 0,5 olacak şekilde
eşleştirirsin (Ödev 18):

| Ne | Anlamı |
|---|---|
| **TP** | GT bir izle eşleşti |
| **FN** | GT var ama eşleşen iz yok (kaçırılan) |
| **FP** | Ekranda iz var ama gerçekte nesne yok (sahte) |
| **IDSW** | Bir GT'nin eşleştiği iz kimliği, en son eşleştiği kimlikten farklı |

```
MOTA = 1 − (FN + FP + IDSW) / GT_toplam        (1 en iyi; negatif bile olabilir)
```

MOTA, tespit hatalarını (FN, FP) ağır sayar; IDSW genelde küçük bir paydır. Bu yüzden kimlik
tutarlılığını ayrıca ölçen **IDF1** ve tespit ile eşleştirmeyi dengeli tartan **HOTA** da kullanılır.
HOTA bugün standart. Mülakatta "MOTA neyi kaçırır?" sorusunun cevabı bu.

**Bir parametrenin etkisini ölçmek:** Testlerdeki sahnede hedef 4 kare görünmüyor.
- `max_kayip = 2`: iz örtülme bitmeden silinir, hedef **yeni kimlikle** döner → IDSW 1.
- `max_kayip = 6`: iz bekler, tahminle ilerler, hedef aynı kimlikle devam eder → IDSW 0.

Bedeli ne? `max_kayip` büyüdükçe gerçekten çıkıp giden hedeflerin izleri ekranda daha uzun "hayalet"
kalır, yanlış eşleşme riski artar. Ayar, sahneye ve kare hızına göre ölçülerek seçilir.

## Görev
`cozum.cpp`'de:
1. `id_degisimi(kareler)`: her GT için en son eşleştiği iz kimliğini bir `unordered_map<int,int>`'te tut.
2. `mota(fn, fp, idsw, gt_toplam)`
3. `degerlendir(sahne, ayar, eslesme_iou)`: `takipci.hpp`'deki hazır `Takipci`'yi koştur, her karede
   `eslestir` ile GT ↔ çıktı eşle, sayıları topla, sonra 1 ve 2'yi kullan.

## İpuçları
<details><summary>İpucu 1</summary><code>id_degisimi</code>: <code>auto it = son.find(e.gt); if (it != son.end() &amp;&amp; it-&gt;second != e.iz) ++n; son[e.gt] = e.iz;</code></details>
<details><summary>İpucu 2</summary><code>degerlendir</code>'de her kare için iki <code>std::vector&lt;Kutu&gt;</code> kur: GT kutuları ve çıktı kutuları. <code>eslestir(gt_kutulari, cikti_kutulari, eslesme_iou)</code> sonucundaki her (i, j) çifti için <code>{kare.gt[i].id, cikti[j].id}</code>.</details>
<details><summary>İpucu 3</summary><code>Takipci</code>'yi döngünün <b>dışında</b> bir kez kur. Her karede yeniden kurarsan hiçbir iz onaylanamaz.</details>

## Tuzak
- GT'nin eşleşmediği kareler IDSW sayılmaz. Kimlik değişimi, eşleştiği **son** kimliğe göre ölçülür.
- MOTA'da bölme: `int`'leri bölmeden önce `double`'a çevir (Ödev 01).

## Zorlu ek (~20 dk)
1. `max_kayip`'i 0'dan 10'a tara, her biri için IDSW ve MOTA'yı yazdır (küçük bir tablo). Hangi
   değerden sonra iyileşme duruyor? Neden?
2. Sahneye 3. kareden sonra hep aynı yerde duran bir "parlama" ekle (`sabit_yanlis`). `onay_isabet`'i
   artırmak bu FP'yi engeller mi? Neden engellemez, ne engeller?
3. IDF1'i araştır ve tek cümleyle MOTA'dan farkını yaz.

## Sesli anlat
> "MOTA'yı tanımla. IDSW nedir, nasıl sayılır? MOTA neden kimlik tutarlılığını iyi ölçmez, bunun için ne
> kullanılır? `max_kayip`'i nasıl seçerdin, ölçerek anlat."

## Bu işte nerede karşına çıkar
`stereo-3d-mot`'ta KITTI üzerinde tam olarak bu ölçümü yaptın ve IDSW'lerin coasting izlerin donuk
kutusundan geldiğini buldun. Bu ödevden sonra o bulguyu mülakatta sayılarla anlatabilirsin.
