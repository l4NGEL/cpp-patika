#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

// ---- Bayt okuma / yazma -------------------------------------------------------------------
// Little-endian (LE): düşük bayt önce. 0x1234 → {0x34, 0x12}. x86, ARM, MAVLink, CAN çoğunlukla LE.
// Big-endian (BE, "ağ sırası"): yüksek bayt önce. 0x1234 → {0x12, 0x34}. TCP/IP başlıkları BE.
// Kaydırma ve | ile yaz: makinenin kendi sırasından bağımsız çalışır.
std::uint16_t oku_u16_le(const std::uint8_t* p);
std::int16_t oku_i16_le(const std::uint8_t* p);   // işaretli: 0xFF6A → -150
std::uint32_t oku_u32_le(const std::uint8_t* p);
std::uint32_t oku_u32_be(const std::uint8_t* p);
void yaz_u16_le(std::uint8_t* p, std::uint16_t deger);
void yaz_u32_le(std::uint8_t* p, std::uint32_t deger);

// ---- CRC-16/CCITT-FALSE --------------------------------------------------------------------
// Başlangıç 0xFFFF, polinom 0x1021, her bayt yüksek bitten işlenir, sonda XOR yok.
// Kontrol değeri: "123456789" → 0x29B1.
std::uint16_t crc16_ccitt(const std::uint8_t* veri, std::size_t n);

// ---- Telemetri paketi (12 bayt) ------------------------------------------------------------
//  [0]    0xAA   senkron
//  [1]    0x55   senkron
//  [2..3] kimlik     u16 LE
//  [4..5] irtifa_dm  i16 LE   (desimetre, negatif olabilir)
//  [6..9] zaman_ms   u32 LE
//  [10..11] CRC      u16 LE   (bayt 2..9 üzerinden, yani yalnız 8 baytlık gövde)
struct Telemetri {
    std::uint16_t kimlik;
    std::int16_t irtifa_dm;
    std::uint32_t zaman_ms;
};
constexpr std::size_t PAKET_BOYU = 12;

std::vector<std::uint8_t> paket_yap(const Telemetri& t);
// Boy yanlışsa, senkron yanlışsa ya da CRC tutmuyorsa std::nullopt.
std::optional<Telemetri> paket_coz(const std::vector<std::uint8_t>& b);

// ---- Neden struct'ı memcpy'lemiyoruz? --------------------------------------------------------
struct DolguluBaslik {
    std::uint8_t tip;
    std::uint32_t zaman;
};
// sizeof(DolguluBaslik) ile alanların boyutları toplamı arasındaki farkı döndür (derleyicinin dolgusu).
std::size_t dolgu_bayti_sayisi();
