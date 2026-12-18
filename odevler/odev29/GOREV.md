# Ödev 29 · Hata ayıklama: debugger ve AddressSanitizer

**Süre:** ~50 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 29`

## Bugünün fikri
Bu sefer kodu sen yazmıyorsun: `cozum.cpp` **bilerek bozuk** geliyor. Altı fonksiyonun her birinde bir
hata var. Görevin hepsini **sistematik** biçimde bulup düzeltmek. Tahminle değil, araçla.

**AddressSanitizer (ASan).** Derleyici her bellek erişiminin yanına kontrol ekler. Dizi sınırı aşımı, silinmiş
belleğe erişim, çift silme olduğu **anda** program durur ve rapor yazar:

```
==1234==ERROR: AddressSanitizer: heap-buffer-overflow on address 0x... READ of size 4
    #0 son_n  cozum.cpp:18          ← HATANIN OLDUĞU SATIR
    #1 main   test.cpp:20
0x... is located 0 bytes after 20-byte region     ← 5 int'lik dizinin hemen SONU
allocated by thread T0 here: ...                  ← bellek nerede ayrılmıştı
```

Debug derlemede `vector`'ün kendi sınır kontrolü de var: `[]` ile taşarsan ASan'dan önce
`Assertion failed: vector subscript out of range` görebilirsin. Onda satır numarası yok; debugger'ın
çağrı yığını sana yeri gösterir.

Okuma sırası: **hata türü** (overflow, use-after-free...) → **ilk `#0` satırı** (nerede) → **"located ... after"**
(ne kadar taştı) → **allocated / freed by** (bellek kimin). Bu ödev otomatik olarak `/fsanitize=address`
ile derleniyor.

**Debugger.** ASan'ın yakalamadığı mantık hataları ve sonsuz döngüler için:
- Visual Studio: `odev29` klasörünü değil, `cpp-patika` klasörünü **Dosya → Aç → Klasör** ile aç; CMake
  hedefi olarak `odev29.exe`'yi seç.
- **F9** kesme noktası, **F5** başlat, **F10** satır satır, **F11** fonksiyonun içine gir, **Shift+F11** çık.
- **Yerel Değişkenler** penceresi: her adımda `lo`, `hi`, `orta` ne oluyor?
- Asılı kalan programda **Tümünü Kes (Ctrl+Alt+Break)**: program o anda nerede?

## Yöntem
Her hata için aynı döngü:
1. Çalıştır. **İlk** hatayı oku (en üstteki `[X]` ya da ASan raporu). Sonrakilere bakma, ilki diğerlerine yol açmış olabilir.
2. Hatayı **açıklayan** cümleyi kur: "5 elemanlı vektörün 5. indeksini okuyor çünkü döngü `<=`."
3. En küçük düzeltmeyi yap, tekrar çalıştır.

## İpuçları
Önce kendin dene. Takılırsan hangi fonksiyonda hangi hata türü olduğunu gör:
<details><summary>Fonksiyon 1–2</summary><code>ortalama</code>: iki hata (tamsayı bölmesi, boş vektör). <code>son_n</code>: bunu ASan'dan önce Debug STL'nin kendi kontrolü yakalar: <code>vector subscript out of range</code>. Mesajda senin satırın yok; debugger'da çalıştır, durunca <b>Çağrı Yığını</b> (Call Stack) penceresinde <code>son_n</code>'e çift tıkla.</details>
<details><summary>Fonksiyon 3–4</summary><code>en_buyuk_alan_sonra_ekle</code>: ASan heap-use-after-free (push_back neyi geçersiz kılar? Ödev 02). <code>ters_kopya</code>: ASan heap-buffer-overflow, yazma.</details>
<details><summary>Fonksiyon 5–6</summary><code>esik_ustu_say</code>: derleyici <b>uyarısını</b> oku (C4700). <code>ikili_ara</code>: bekçi "KİLİTLENDİ" der; debugger'da 4'ü ararken <code>lo</code> ve <code>orta</code>'yı izle.</details>

## Tuzak
- Hatanın belirtisini (çökme) gizlemek, nedenini düzeltmek değildir. `try/catch` ile ASan'ı susturamazsın; susturmaya da çalışma.
- Debug'da çalışıp Release'te bozulan kod genelde tanımsız davranıştır (5. fonksiyon gibi).

## Zorlu ek (~15 dk)
`ortak/kontrol.hpp`'yi oku: `KONTROL` makrosu nasıl `__FILE__` ve `__LINE__`'ı yakalıyor, `#ifade`
ne yapıyor? `do { ... } while (0)` neden var?

## Sesli anlat
> "Programın ara sıra çöküyor. Nereden başlarsın? ASan neyi yakalar, neyi yakalamaz? Use-after-free'ye
> bir örnek ver. Debugger'da hangi adımları izlersin?"

## Bu işte nerede karşına çıkar
`aviyonik-veriyolu`'nu ASan ile temiz çalıştırdın. Mülakatta "en zor bulduğun hata" sorusuna bu ödevdeki
adımlarla cevap ver: belirti → araç → neden → düzeltme → bir daha olmaması için test.
