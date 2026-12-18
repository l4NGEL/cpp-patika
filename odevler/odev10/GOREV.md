# Ödev 10 · NMS (Non-Maximum Suppression)

**Süre:** ~40 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 10`

## Bugünün fikri
Dedektörler aynı hedefe çoğu zaman birkaç kutu birden çizer. NMS, her hedef için en güvenli kutuyu
tutup ona çok benzeyen (IoU'su yüksek) diğerlerini atar. Haftanın her şeyi burada: struct, IoU,
sıralama, lambda, vector.

Açgözlü NMS:
```
güvene göre azalan sırala
tutulanlar = []
her tespit d için (sırayla):
    tutulanlardaki aynı sınıftan hiçbir kutuyla IoU > eşik değilse -> d'yi tut
```

`tespit.hpp`'de `Tespit` yapısı ve çalışan bir `iou` hazır.

## Görev
`nms` fonksiyonunu yaz. Davranışın ayrıntıları `cozum.hpp`'de. Testlerdeki 5 durum:
1. Aynı hedefe üç kutu
2. **Zincir:** A, B'yi bastırır. B gittiği için C'yi bastıramaz.
3. Farklı sınıflar
4. Eşiğe tam eşit IoU
5. Boş girdi

## İpuçları
<details><summary>İpucu 1</summary>Sıralama: Ödev 09'daki <code>stable_sort</code> (eşitlerde sıra korunsun).</details>
<details><summary>İpucu 2</summary>"Bastırılmış mı?" sorusunu tutulanlar listesine sor, orijinal listeye değil. Zincir testi tam bunu kontrol ediyor. <code>std::none_of(tutulanlar.begin(), tutulanlar.end(), [&amp;](const Tespit&amp; k) { ... })</code> güzel bir yol.</details>
<details><summary>İpucu 3</summary>Lambda içinde <code>d</code>'yi ve <code>iou_esigi</code>'ni kullanacaksın. Yakalama listesi ne olmalı?</details>

## Tuzak
Zincir testi, bastırılan bir kutunun başka bir kutuyu bastırmasını yakalar. Bu, "her kutuyu her
kutuyla karşılaştırıp düşük güvenliyi sil" diye yazılan sezgisel çözümün hatası.

## Zorlu ek (~20 dk)
1. Karmaşıklık: n tespitte senin NMS'in en kötü durumda kaç IoU hesaplar? Büyük-O ile yaz.
2. **Soft-NMS** yaz: bastırmak yerine güveni `guven *= (1 - iou)` ile düşür, sonra yeniden
   sırala; güveni `0.001`'in altına düşeni at. `soft_nms` adıyla ekle ve 2 kontrol yaz: üst üste
   binen iki kişi (iki ayrı hedef!) senaryosunda normal NMS birini kaybederken Soft-NMS ikisini de tutsun.

## Sesli anlat
> "NMS'i tahtada anlat (sözde kodla). Neden önce güvene göre sıralıyoruz? Eşik çok düşük/yüksek
> olursa ne olur? Kalabalık sahnede (yan yana iki drone) NMS'in sorunu ne, ne yapılabilir?"

## Bu işte nerede karşına çıkar
YOLO'nun son adımı. `iha-takip`'te TensorRT çıktısından sonra C++ tarafında bu fonksiyon çalışıyor.
YOLO26 gibi yeni modeller "NMS'siz" çalışabiliyor. Neden tercih edildiğini de söyleyebilmelisin
(gecikme, dağıtım kolaylığı).
