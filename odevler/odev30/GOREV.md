# Ödev 30 · Tam prova: tahtada yaz, sonra anlat

**Süre:** 60 dk kod + 30 dk anlatım · **Dokunacağın dosya:** `cozum.cpp` · **Çalıştır:** `.\kontrol.ps1 30`

## Kurallar
Bu ödev bir sahte mülakat. Önce kurallar:
1. **Saat tut: 60 dakika.** Bitmezse nerede kaldığını not et; o konu yarınki tekrar listesine girer.
2. **Bakma:** eski ödevler, kartlar, internet, yapay zekâ yok. Yalnız `cozum.hpp`'deki imzalar ve bu dosya.
3. **Önce kâğıt:** her bölüme başlamadan 2–3 dakika kâğıda yaz ya da çiz (tahta yerine). Mülakatta
   önce düşünceni anlatırsın, sonra kodlarsın.
4. Bitirince her bölümü **sesli** anlat. Telefonla kaydet, dinle.

## Bölümler
| # | Konu | Hedef süre | Mülakatta sorulma şekli |
|---|---|---|---|
| 1 | IoU | 8 dk | "İki kutunun IoU'sunu hesaplayan fonksiyonu yaz." |
| 2 | NMS | 12 dk | "Dedektör aynı nesneye 5 kutu verdi. Ne yaparsın? Kodla." |
| 3 | Kalman (1B sabit hız) | 25 dk | "F, P, Q, H, R, K nedir? Tahmin ve güncelleme denklemlerini yaz." |
| 4 | Thread güvenli kuyruk | 15 dk | "Kamera thread'inden işleme thread'ine kare nasıl aktarırsın?" |

Kalman için tahtada önce şunları yazabilmelisin:
```
tahmin:     x = F x              P = F P Fᵀ + Q
güncelleme: y = z − H x          S = H P Hᵀ + R          K = P Hᵀ S⁻¹
            x = x + K y          P = (I − K H) P (I − K H)ᵀ + K R Kᵀ     (Joseph)
```
ve her matrisin **ne anlama geldiğini** bir cümleyle söyleyebilmelisin.

## Anlatım (30 dk)
Kod bittikten sonra, sırayla ve kâğıda bakmadan:
1. **Kalman'ı türet:** "Sabit hızlı bir hedef. Durumu ne seçerim, F neden böyle, Q neyi temsil eder,
   R'yi büyütürsem filtre nasıl davranır?"
2. **Projeni anlat (5 dk):** `iha-takip` ya da `stereo-3d-mot`. Hattın aşamaları, kullandığın C++ yapıları
   (RAII, thread, kuyruk, Eigen), ölçtüğün sayılar, en zor hata.
3. **C++ soruları (her biri 1 dk):** referans ile işaretçi farkı · üçler/beşler kuralı · `unique_ptr`
   ile `shared_ptr` · `std::move` ne yapar · `virtual` yıkıcı neden · veri yarışı ve deadlock ·
   `vector` neden geçersiz kılınır · Debug/Release.

## İpucu yok
Bu ödevde ipucu yok. Takıldığın yeri not et: Pazartesi sabahki tekrar listen o not.

## Sesli anlat
> "Kalman filtresinin matrislerini bir hedef takip örneği üzerinden anlat. Sonra kendi takip sistemini
> kameradan ekrana kadar anlat."

## Bu işte nerede karşına çıkar
Mülakatın ta kendisi. 14 Aralık'ta takıldığın soru buydu; bu sefer cevabın hazır.
