# Ödev 05 · İlk görüntü işleme: 3×3 filtre ve eşikleme

**Süre:** ~60 dk · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 05`

## Bugünün fikri
Haftanın her şeyi burada birleşiyor: dizi, referans, sınıf, iç içe döngü.

**Ortalama filtresi:** her pikselin yeni değeri, kendisi ve 8 komşusunun ortalaması. Gürültüyü
(tek başına parlayan pikselleri) bastırır, görüntüyü biraz bulanıklaştırır.

```
 komşuluk (dx, dy):   (-1,-1) (0,-1) (1,-1)
                      (-1, 0) (0, 0) (1, 0)
                      (-1, 1) (0, 1) (1, 1)
```

**Kenar sorunu:** sol üst köşedeki pikselin 9 değil 4 komşusu var (kendisi dahil). Bu ödevde yalnız
görüntünün **içinde kalan** komşuların ortalaması alınıyor, yani böleni de onların sayısı.

**Eşikleme:** filtreden sonra "bu piksel sıcak mı?" sorusunu evet/hayıra çevirir (255 / 0). Sonuç bir
**maske**: hedefin nerede olduğunu gösterir. Testin son bölümünde termal kamerada küçük bir sıcak hedef
ve tek piksellik bir gürültü var. Filtre + eşik gürültüyü siliyor, hedefi bırakıyor.

`Goruntu` sınıfı `goruntu.hpp`'de hazır (Ödev 04'ün çalışan hâli). Önce onu oku ve kendi
çözümünle karşılaştır.

## Görev
1. `ortalama_filtre3(g)`: yukarıdaki filtre. Girdiye dokunma, **yeni** bir görüntü döndür. Yuvarlama:
   en yakın tamsayı, x.5 yukarı.
2. `esikle(g, esik)`: `> esik` → 255, değilse 0.
3. `beyaz_say(g)`: 255 olan piksel sayısı.

## İpuçları
<details><summary>İpucu 1</summary>Dış iki döngü <code>y</code> ve <code>x</code> üzerinde (önce y: satır satır, bellekte sırayla). İç iki döngü <code>dy</code> ve <code>dx</code> için -1..1. Komşu <code>(x+dx, y+dy)</code> <code>icinde_mi</code> ise topla, sayacı artır.</details>
<details><summary>İpucu 2</summary>Tamsayıda yuvarlama: <code>(toplam + sayi / 2) / sayi</code>. Neden işe yaradığını bir örnekle dene: 1/2 ve 1/3.</details>
<details><summary>İpucu 3</summary>Sonucu yazmak için en başta <code>Goruntu sonuc(g.genislik(), g.yukseklik());</code> oluştur ve <b>yalnız ona</b> yaz.</details>

## Tuzak
Sonucu girdinin üzerine yazarsan (in-place), bir sonraki pikselin hesabı **zaten filtrelenmiş**
komşuları kullanır ve sonuç yanlış çıkar. `const Goruntu&` bunu zaten engelliyor. Peki `const`
olmasaydı ve yerinde yapman gerekseydi ne yapardın?

## Zorlu ek (~20 dk): ayrılabilir filtre
`ortalama_filtre3_ayrik(g)`: aynı sonucu iki geçişte üret. Önce her piksel için yatayda 1×3 **toplam
ve sayı**, sonra dikeyde 3×1. Yuvarlamayı yalnız en sonda yap (ara sonucu yuvarlarsan sonuç kayar,
neden?). `test.cpp`'ye testin içindeki 3 görüntünün her birinde iki fonksiyonun **her pikselde** aynı
sonucu verdiğini kontrol eden bir döngü ekle.

## Sesli anlat
> "3×3 ortalama filtresinin karmaşıklığı nedir? Görüntü 1920×1080, filtre k×k olsaydı? Kenarlarda
> hangi seçenekler var (sıfırla doldurmak, kenarı tekrarlamak, yalnız içtekiler)? 'Ayrılabilir
> filtre' (separable) bu hesabı nasıl hızlandırır?"

(Ayrılabilirlik ipucu: 3×3 ortalama = önce yatay 1×3, sonra dikey 3×1. 9 yerine 6 işlem.
k×k için k² yerine 2k.)

## Bu işte nerede karşına çıkar
`cv::blur`, `cv::GaussianBlur`, `cv::threshold`. Hepsi bu döngünün hızlandırılmış hâli. Kenar seçenekleri
OpenCV'de `BORDER_REFLECT`, `BORDER_CONSTANT` vb. Bu ödevdeki "yalnız içtekiler" yöntemi onlardan biri
değil, ama fikir aynı.

