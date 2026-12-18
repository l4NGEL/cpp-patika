# Ödev 19 · Mini takipçi: tespit → tahmin → eşleştirme → iz

**Süre:** ~50 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 19`

## Bugünün fikri
Son dört günün bütün parçaları tek bir fonksiyonda birleşiyor. Her kare için:

```
tespitler ──┐
            ▼
  1. her iz: tahmin()                         (Kalman'ın tahmin adımı, Ödev 14–15)
  2. tahmini kutular × tespitler → eşleştir   (Ödev 18)
  3. eşleşen iz:      guncelle(), isabet++, kayip = 0
  4. eşleşmeyen iz:   kayip++                 (örtülme olabilir: hemen silme)
  5. sil:             aday iz kaçırdıysa ya da kayip > max_kayip   (Ödev 17)
  6. eşleşmeyen tespit: yeni aday iz
  7. çıktı:           onaylı ve bu karede görülmüş izler
```

`takip_ortak.hpp`'de iki hazır parça var:
- **`KutuFiltresi`:** kutunun merkezini sabit hızla tahmin eden **alfa-beta filtresi**. Kalman'ın
  kararlı duruma oturmuş, K'sı sabitlenmiş hâli gibi düşün. `tahmin()` merkez += hız, `guncelle(z)` merkez
  ve hızı yenilikle düzeltir. Gerçek takipçide yerine Ödev 15'teki Kalman'ı koyarsın.
- **`eslestir`:** Ödev 18'in çalışan hâli.

**Neden tahmini kutuyla eşleştiriyoruz?** Hedef hareket ediyor. Önceki karenin kutusuyla eşleştirsen
hızlı hedefte IoU düşer ve iz kopar. Tahmin, kutuyu hedefin bu karede olması gereken yere taşır.
Örtülmede de aynı tahmin izi ilerletir. Hedef geri geldiğinde tahmini kutu onu bekliyor olur.

## Görev
`cozum.cpp`'de `Takipci::adim`'ı yaz. 7 adım `cozum.hpp`'de tek tek yazıyor.

## İpuçları
<details><summary>İpucu 1</summary>Tahminlerden sonra <code>std::vector&lt;Kutu&gt; tahminler;</code> topla (her iz için <code>iz.filtre.kutu()</code>). <code>eslestir(tahminler, tespitler, ayar_.min_iou)</code>'nun döndürdüğü indeksler <code>izler_</code> ve <code>tespitler</code>'e karşılık gelir.</details>
<details><summary>İpucu 2</summary>Silmeyi <b>yeni izleri eklemeden önce</b> yap. Yoksa daha yeni eklenmiş adaylar da silinecekler arasında incelenir. Silmek için Ödev 09'daki <code>erase(remove_if(...), end())</code> deyimi.</details>
<details><summary>İpucu 3</summary>Yeni iz: <code>izler_.push_back({sonraki_id_++, KutuFiltresi(tespitler[j]), 1, 0});</code></details>
<details><summary>İpucu 4</summary>Çıktıyı id'ye göre sırala. <code>izler_</code> zaten ekleme sırasında, yani id sırasında; yine de sıralamak sağlam bir alışkanlık.</details>

## Tuzak
- İndeksler: `eslestir` silmeden **önce** çağrılıyor, döndürdüğü indeksler o anki `izler_` sırasına göre.
  Önce silip sonra bu indeksleri kullanırsan yanlış izi güncellersin. Sıra: güncelle → kaçırdı → sil → ekle.
- Yeni izin ilk karesinde `isabet = 1`. `onay_isabet = 1` ise aynı karede ekrana çıkmalı (son test).

## Zorlu ek (~20 dk)
1. `KutuFiltresi` yerine Ödev 15'teki `SabitHizKalman`'ı kullan (kutu boyutunu ayrıca yumuşat). Testler
   hâlâ geçiyor mu?
2. Kesişen iki hedef senaryosu ekle: biri sağa, biri sola gidiyor, ortada üst üste biniyorlar. Kimlikler
   değişiyor mu? Değişiyorsa neden? (Yarın bunu ölçeceksin.)

## Sesli anlat
> "Çoklu hedef takibinin bir karesini baştan sona anlat. Eşleştirmeyi neden tahmini kutuyla yaparız?
> Örtülmede ne olur? Yanlış alarm neden kimlik almaz? `max_kayip` ve `onay_isabet` neyin ödünleşimi?"

## Bu işte nerede karşına çıkar
Bu yapı SORT'un kendisi (Kalman + IoU eşleştirme + min_hits + max_age). `iha-takip`'teki ByteTrack buna
düşük güvenli tespitlerle ikinci bir eşleştirme turu ekler. Mülakatta "takipçin nasıl çalışıyor?"
sorusunun cevabı bu yedi adım.
