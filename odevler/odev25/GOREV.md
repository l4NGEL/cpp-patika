# Ödev 25 · Bayt paketi: endianness, CRC ve dolgu

**Süre:** ~50 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 25`

## Bugünün fikri
Gimbal, otopilot, seri port, CAN: hepsi sana **bayt dizisi** yollar. Bu baytlardan sayıları çıkarmak
gömülü ve savunma işlerinin günlük işidir.

**Endianness.** `0x1234` iki bayttır. Hangisi önce gelir?
- Little-endian (LE): `34 12`. x86, ARM, MAVLink, CANopen.
- Big-endian (BE): `12 34`. Ağ protokolleri ("network byte order").

Kaydırma ve `|` ile birleştirirsen kod makineden bağımsız çalışır:

```cpp
uint16_t deger = p[0] | (p[1] << 8);        // LE
```

**CRC.** Hatta bir bit bozulursa nasıl anlarsın? Gönderen veriden 16 bitlik bir özet (CRC) hesaplar ve
pakete ekler; alıcı aynısını hesaplar, tutmazsa paketi atar. Basit toplamdan güçlüdür: bütün tek bit
hatalarını ve 16 bite kadar ardışık hataları yakalar.

**Neden `memcpy(&yapi, tampon, sizeof(yapi))` yapmıyoruz?**
1. **Dolgu (padding):** derleyici alanları hizalamak için araya boş bayt koyar. `{uint8_t; uint32_t;}`
   5 değil 8 bayttır; paket 5 bayt.
2. **Endianness:** karşı taraf BE yolluyorsa sayılar ters çıkar.
3. **Hizalama:** bazı işlemciler hizasız `uint32_t` okumasında hata verir.

Alan alan, kaydırarak okumak üçünden de kurtarır.

## Görev
`cozum.cpp`'de sırayla:
1. `oku_*` ve `yaz_*` fonksiyonları.
2. `crc16_ccitt` (algoritma `cozum.hpp`'de ve TODO'da yazıyor).
3. `paket_yap` ve `paket_coz` (paket düzeni `cozum.hpp`'de).
4. `dolgu_bayti_sayisi()`.

## İpuçları
<details><summary>İpucu 1</summary><code>p[3] &lt;&lt; 24</code>: <code>p[3]</code> önce <code>int</code>'e yükselir; 0xFF &lt;&lt; 24 işaretli <code>int</code>'i taşırır. Önce çevir: <code>static_cast&lt;std::uint32_t&gt;(p[3]) &lt;&lt; 24</code>.</details>
<details><summary>İpucu 2</summary>CRC'de her adımdan sonra <code>crc</code>'yi 16 bitte tut: <code>crc</code>'yi <code>std::uint16_t</code> tanımla ve kaydırma sonucunu <code>static_cast&lt;std::uint16_t&gt;</code> ile geri yaz.</details>
<details><summary>İpucu 3</summary><code>paket_coz</code>: önce boy, sonra senkron, sonra <code>crc16_ccitt(b.data() + 2, 8)</code> ile <code>oku_u16_le(b.data() + 10)</code> karşılaştırması. Hepsi geçerse alanları oku.</details>

## Tuzak
- `char` işaretli olabilir: `char c = 0xFF;` → -1. Ham bayt için her zaman `std::uint8_t`.
- CRC'yi senkron baytlarını da katarak hesaplamak: bu protokolde CRC yalnız 8 baytlık gövdeyi kapsar.
  Protokol belgesi ne diyorsa o.
- Akışta paket sınırı belli değildir: gerçek alıcı baytları tamponda biriktirir, `AA 55` arar, boy kadar
  bekler, CRC tutmazsa bir bayt kayıp yeniden arar.

## Zorlu ek (~20 dk)
1. `std::vector<Telemetri> akistan_coz(const std::vector<uint8_t>& akis)`: araya çöp baytlar ve bozuk
   paketler karışmış bir akıştan geçerli paketleri çıkar (yukarıdaki son tuzak).
2. `#pragma pack(push, 1)` ile `DolguluBaslik`'ın boyutu ne olur? Bu neden yine de taşınabilir bir çözüm değil?

## Sesli anlat
> "Little ve big-endian farkı nedir, kodda nasıl ele alırsın? CRC ne işe yarar, toplamdan farkı ne?
> Bir struct'ı ağdan gelen tampona memcpy'lemek neden riskli?"

## Bu işte nerede karşına çıkar
`aviyonik-veriyolu`'ndaki 1553B ve CAN/ISO-TP çerçeveleri, `yer-istasyonu-qt`'deki MAVLink ve
`cihaz-izleme-qt`'deki Modbus (CRC-16) tam olarak bu işi yapıyor.
