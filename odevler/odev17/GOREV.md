# Ödev 17 · İz deposu: unordered_map ve izin yaşam döngüsü

**Süre:** ~45 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 17`

## Bugünün fikri
Takipçi her hedef için bir **iz** (track) tutar: kimliği, son kutusu, kaç kez görüldüğü, kaç karedir
görülmediği. İzlere kimlikle hızlı ulaşmak için `std::unordered_map<int, Iz>` kullanılır.

Her izin bir yaşam döngüsü var:

```
          ekle()                 isabet sayısı ≥ onay
  ──────►  YENİ  ─────────────────────────────────►  ONAYLI  ◄───────┐
            │                                         │              │ isabet()
            │ kaçırdı() (henüz onaylanmamıştı)        │ kaçırdı()    │
            ▼                                         ▼              │
         SİLİNİR                                    KAYIP  ──────────┘
       (temizle'de)                                   │ kayıp > max_kayıp
                                                      ▼
                                                   SİLİNİR (temizle'de)
```

- **Yeni (tentative):** Tek karelik yanlış alarmlar kimlik almasın diye iz birkaç kez görülene kadar
  "aday"dır. Aday iz bir kez kaçırılırsa hemen silinir.
- **Onaylı:** Ekrana çıkan izler bunlar.
- **Kayıp:** Örtülme. Hedef birkaç kare görünmeyebilir. İz hemen silinmez, `max_kayip` kare beklenir.
  Bu sürede geri gelirse **aynı kimlikle** devam eder. ID değişimini önleyen şey bu.

`unordered_map` hatırlatması:
```cpp
std::unordered_map<int, Iz> m;
m.emplace(id, iz);                  // ekle
auto it = m.find(id);               // ara: bulamazsa it == m.end()
for (auto& [id, iz] : m) { ... }    // dolaş (sıra YOK)
it = m.erase(it);                   // sil ve bir sonrakine geç
```

## Görev
`cozum.cpp`'de `IzDeposu`'nun metotları (davranışlar `cozum.hpp`'de):
`ekle`, `isabet`, `kacirdi`, `temizle`, `bul`, `onayli_idler`.

## İpuçları
<details><summary>İpucu 1</summary><code>ekle</code>: <code>int id = sonraki_id_++;</code> sonra <code>Iz iz; iz.id = id; ...</code> ve <code>izler_.emplace(id, iz);</code>. onay_isabet 1 ise iz doğrudan Onayli başlar.</details>
<details><summary>İpucu 2</summary><code>isabet</code>/<code>kacirdi</code>: önce <code>auto it = izler_.find(id);</code>, bulunamazsa <code>throw std::out_of_range(...)</code>. Sonra <code>Iz&amp; iz = it-&gt;second;</code></details>
<details><summary>İpucu 3</summary><code>temizle</code>: <code>for (auto it = izler_.begin(); it != izler_.end(); ) { if (silinecek) it = izler_.erase(it); else ++it; }</code></details>
<details><summary>İpucu 4</summary><code>onayli_idler</code>: unordered_map'in sırası yok. Topladıktan sonra <code>std::sort</code>.</details>

## Tuzak
- `for (auto& [id, iz] : izler_) if (...) izler_.erase(id);`: dolaşırken silmek, o elemanın iterator'unu
  geçersiz kılar ve tanımsız davranıştır. `erase`'in döndürdüğü iterator'u kullan.
- Silinen bir izin kimliği **asla yeniden kullanılmaz**. Kimlik 3 silindiyse yeni iz 3 değil, sıradaki
  numarayı alır. Aksi hâlde başka bir hedef eski hedefin kimliğini devralır ve ölçümde ID değişimi gibi görünür.
- `izler_[id]` ile okumak, yoksa **sessizce boş bir iz ekler**. Arama için `find` kullan.

## Zorlu ek (~15 dk)
1. `std::map<int, Iz>` ile değiştir. `onayli_idler`'deki `sort`'a hâlâ gerek var mı? 10 000 izde hangisi
   hızlı? Önce tahmin et, sonra ölç.
2. İzlere bir "geçmiş" ekle: son 30 merkez noktası (`std::deque<std::pair<double,double>>`, 30'u geçince
   baştan at). Neden `vector` değil de `deque`?

## Sesli anlat
> "İzin yaşam döngüsünü çiz. Neden yeni izler hemen ekrana çıkmıyor? Neden kayıp iz hemen silinmiyor?
> `max_kayip` çok büyük ya da çok küçük olursa ne olur? `unordered_map`'te dolaşırken nasıl silersin?"

## Bu işte nerede karşına çıkar
SORT/ByteTrack'teki `min_hits` (onay) ve `max_age` (kayıp) parametreleri bunlar. `stereo-3d-mot`'taki
IDSW'lerin coasting izlerin donuk kutularından geldiğini bulmuştun; bu ödev o mekanizmanın kendisi.
