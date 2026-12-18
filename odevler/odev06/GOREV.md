# Ödev 06 · Elle bellek: new[], delete[] ve üçler kuralı

**Süre:** ~35 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 06`

## Bugünün fikri
Şimdiye kadar `std::vector` belleği bizim yerimize yönetti. Bugün bunu elle yapacağız. Amaç, vector'ün
içinde ne olduğunu görmek ve mülakatın en klasik sorusuna hazır olmak.

```cpp
std::uint8_t* p = new std::uint8_t[n];  // öbekte (heap) n bayt ayır
delete[] p;                             // [] ile ayrılan [] ile silinir
```

Bir sınıf ham işaretçiyle bellek tutuyorsa, derleyicinin kendiliğinden yazdığı kopya kurucu
**sadece işaretçiyi kopyalar** (sığ kopya). İki nesne aynı belleği gösterir. İkisinin yıkıcısı
da çalışınca aynı bellek iki kez silinir ve program çöker.

**Üçler kuralı:** yıkıcı, kopya kurucu ya da kopya atama operatöründen birini kendin yazman
gerekiyorsa, büyük olasılıkla üçünü de yazman gerekiyordur.

## Görev
`cozum.cpp`'de dört şeyi yaz:
1. **Kurucu:** belleği ayır, her baytı `baslangic` yap, sayacı artır.
2. **Yıkıcı:** belleği geri ver, sayacı azalt.
3. **Kopya kurucu:** **kendi** belleğini ayır, içeriği kopyala, sayacı artır.
4. **Atama operatörü:** eski belleği bırak, yenisini kopyala. Kendine atamada bozulmasın.

## İpuçları
<details><summary>İpucu 1</summary>Kopyalamak için döngü yazabilir ya da <code>std::copy(kaynak, kaynak + n, hedef)</code> kullanabilirsin (<code>&lt;algorithm&gt;</code>).</details>
<details><summary>İpucu 2</summary>Atamada en basit güvenli sıra: <b>önce</b> yeni belleği ayırıp kopyala, <b>sonra</b> eskiyi sil, sonra işaretçiyi değiştir. Böylece kendine atama da, <code>new</code>'in istisna fırlatması da sorun olmaz.</details>
<details><summary>İpucu 3</summary>Daha zarif yol (copy-and-swap): parametreyi değerle al, <code>std::swap</code> ile üyeleri değiş tokuş et. Bildirimi değiştirmeden de yapılabilir: içeride <code>HamTampon gecici(diger);</code> oluşturup takas et.</details>

## Tuzak
`delete` ile `delete[]`'i karıştırmak tanımsız davranıştır (undefined behavior): bazen çalışır gibi
görünür, bu yüzden en tehlikeli hata türüdür. Kopya kurucuda sayacı artırmayı unutursan kapsam
sonunda sayaç eksiye düşer. Test bunu yakalar.

## Zorlu ek (~15 dk)
Testlerden geçtikten sonra kopya kurucuyu **bilerek** sil (gövdeyi yorum satırı yap ve bildirimi
`= default` yap). Programı çalıştır, ne olduğunu gözle. Sonra geri al. Ardından şunu yaz: neden
`std::vector<std::uint8_t>` kullanan Ödev 04'teki `Goruntu` sınıfında bunların hiçbirini yazmak
zorunda kalmadık? ("Sıfırlar kuralı", rule of zero.)

## Sesli anlat
> "Sığ kopya ile derin kopya farkı nedir? Üçler kuralı (ve beşler kuralı) nedir? Kendine atamada
> ne bozulabilir, nasıl korunursun?"

## Bu işte nerede karşına çıkar
CUDA'da `cudaMalloc`/`cudaFree` ile GPU belleği, sürücülerden gelen kare tamponları: hepsi elle
yönetilen kaynaklar. TensorRT kodunda bu sınıfların "sarmalayıcısını" yazdığında bu kurallar geçerli.
