# Ödev 23 · Üretici-tüketici: condition_variable ile thread güvenli kuyruk

**Süre:** ~50 dk · **Dokunacağın dosya:** `cozum.hpp` · **Çalıştır:** `.\kontrol.ps1 23`

## Bugünün fikri
Kamera thread'i kare **üretir**, dedektör thread'i **tüketir**. Aralarında bir kuyruk var. Kuyruk
boşken tüketici ne yapmalı?
- `while (q.empty()) {}` döngüsü: CPU'yu %100 yakar (busy wait).
- `sleep_for(1ms)` ile yoklamak: gecikme ve boşa uyanma.
- **`std::condition_variable`**: tüketici uyur, üretici "eleman koydum" diye onu uyandırır.

```cpp
std::unique_lock<std::mutex> kilit(m_);
cv_.wait(kilit, [this] { return !q_.empty() || kapali_; });   // koşul doğru olana kadar uyu
```

`wait` kilidi bırakıp uyur, uyanınca kilidi geri alır ve koşulu **tekrar kontrol eder**. Neden?
- **Sahte uyanma (spurious wakeup):** işletim sistemi thread'i sebepsiz uyandırabilir.
- Başka bir tüketici elemanı senden önce almış olabilir.

Koşullu (lambda'lı) `wait` bu kontrolü senin yerine döngüyle yapar. Koşulsuz `wait(kilit)` kullanma.

**Kapatma:** üretici bitince tüketiciler sonsuza dek beklememeli. `kapat()` bayrağı kaldırır ve
`notify_all()` ile hepsini uyandırır; `al()` "boş ve kapalı" görünce false döner, tüketici döngüsü biter.

## Görev
`cozum.hpp`'deki `GuvenliKuyruk<T>`'yi tamamla: `koy`, `al`, `dene_al`, `kapat`, `boyut`.
Bugün bütün kod başlıkta (şablon). `cozum.cpp`'ye dokunma.

## İpuçları
<details><summary>İpucu 1</summary><code>wait</code> için <code>std::unique_lock</code> gerekir (<code>lock_guard</code> olmaz: <code>wait</code> kilidi bırakıp geri alabilmeli).</details>
<details><summary>İpucu 2</summary><code>koy</code>: kilidi bir iç kapsamda (<code>{ }</code>) al ve bırak, <code>notify_one()</code>'ı kapsamın dışında çağır. Uyanan tüketici hemen kilidi alabilir.</details>
<details><summary>İpucu 3</summary><code>al</code>: <code>wait</code>'ten sonra <code>if (q_.empty()) return false;</code> (bu ancak kapalıysa olur). Değilse <code>cikti = std::move(q_.front()); q_.pop(); return true;</code></details>

## Tuzak
- `kapat()`'ta `notify_one()`: yalnız bir tüketici uyanır, diğerleri sonsuza dek bekler. Bekçi yakalar.
- `wait`'i `if` ile sarmak: sahte uyanmada boş kuyruktan `front()` okursun.
- Bu kuyruk sınırsız büyür. Kamera dedektörden hızlıysa bellek dolar; yarın sabit boyutlu tamponla bunu çözeceğiz.

## Zorlu ek (~20 dk)
1. `bool al_sureli(T& cikti, std::chrono::milliseconds sure)` ekle: `wait_for` kullan, süre dolunca false.
2. Üretici-tüketiciyi kamera simülasyonuyla dene: üretici 30 fps (33 ms), tüketici 50 ms sürsün. Kuyruk
   boyutu zamanla ne oluyor?

## Sesli anlat
> "Üretici-tüketici kuyruğunu tahtada yaz. condition_variable neden bir koşul ile bekler? Sahte uyanma
> nedir? Kuyruğu nasıl kapatırsın, neden notify_all?"

## Bu işte nerede karşına çıkar
Mülakatta en sık istenen "tahtada yaz" sorularından biri. Kamera → ön işleme → çıkarım → takip hattında
aşamalar arasındaki her bağlantı böyle bir kuyruk.
