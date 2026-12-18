# Ödev 24 · Halka tampon ve atomic: eski kareyi düşürmek

**Süre:** ~45 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 24`

## Bugünün fikri
Dünkü kuyruk sınırsızdı. Kamera saniyede 30 kare üretir, dedektör 20 kare işlerse kuyruk her saniye 10
kare büyür: bellek dolar ve gecikme sürekli artar. Ekrandaki görüntü birkaç saniye geriden gelir.

**Halka tampon:** sabit boyutlu bir dizi, iki indeks dolaşır. Bellek kurucuda bir kez ayrılır, sonra
hiç `new` yok (gerçek zamanlı sistemlerde istenen budur).

```
kapasite 4, bas_=2, adet_=3:   [ . | . | A | B ]  + [ C | . | . | . ]  →  okunacak: A, B, C
                                       ↑bas_          yazılacak yer: (bas_ + adet_) % 4 = 1
```

Dolunca ne yapılır? İki politika:
- **Yeniyi reddet** (`it` false döner): komut kuyruğu, kayıt. Hiçbir veri kaybolmamalı.
- **En eskinin üstüne yaz** (`ustune_yaz`): canlı görüntü. Yarım saniye önceki kare işe yaramaz; işlenecek
  olan en yenisi. Düşen kareyi say ve raporla.

**atomic:** tek bir değişkenin okunması/yazılması kilitsiz ama bölünmeden yapılır.
`std::atomic<uint64_t> n; ++n;` thread güvenlidir. Ne zaman yeter?
- **Yeter:** birbirinden bağımsız sayaçlar, bayraklar (`std::atomic<bool> dur`).
- **Yetmez:** iki değişkenin birlikte tutarlı olması gerekiyorsa (bas_ ve adet_ gibi). Her biri atomik olsa
  da ikisinin arasında başka bir thread araya girer. O zaman mutex.

## Görev
`cozum.cpp`'de `HalkaTampon`'un bütün üyelerini ve `KareIstatistik`'i yaz.
(Tampon tek thread için; çok thread'li kullanımda dışarıdan Ödev 23'teki gibi kilitlenir.)

## İpuçları
<details><summary>İpucu 1</summary>Kurucuda üye başlatma listesi: <code>: veri_(kapasite)</code>. Sıfır kontrolünü gövdede yapıp fırlat.</details>
<details><summary>İpucu 2</summary><code>cek</code>: <code>cikti = veri_[bas_]; bas_ = (bas_ + 1) % veri_.size(); --adet_;</code></details>
<details><summary>İpucu 3</summary><code>ustune_yaz</code>: doluysa önce bir eleman düşür (<code>bas_</code>'ı ilerlet, <code>adet_</code>'i azalt), sonra <code>it</code>'i çağır. Düşürüp düşürmediğini döndür.</details>

## Tuzak
- `adet_` tutmadan yalnız iki indeksle çalışırsan "boş" ile "dolu" aynı görünür (`bas == son`). Ya adet tut ya da bir yeri hep boş bırak.
- `atomic` üzerinde `n = n + 1` iki ayrı işlemdir (oku, yaz), atomik değildir. `++n` ya da `n.fetch_add(1)`.

## Zorlu ek (~20 dk)
1. Tamponu şablon yap: `template <typename T, std::size_t N> class Halka` ve `std::array<T, N>`.
2. Kapasiteyi 2'nin kuvveti yapıp `% N` yerine `& (N - 1)` kullan. Neden aynı sonucu verir?
3. Tek üretici, tek tüketici (SPSC) için kilitsiz halka tampon araştır: hangi iki indeks neden `atomic`?

## Sesli anlat
> "Kamera dedektörden hızlıysa ne olur? Hangi politikayı seçerdin, neden? atomic ne zaman yeter, ne zaman
> mutex gerekir?"

## Bu işte nerede karşına çıkar
Canlı video hattında "her zaman en yeni kareyi işle" kuralı gecikmeyi sabit tutar. `yer-istasyonu-qt`'deki
video ve telemetri akışlarında, `cihaz-izleme-qt`'deki seri port tamponunda aynı yapı var.
