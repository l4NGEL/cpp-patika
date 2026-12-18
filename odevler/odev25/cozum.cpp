#include "cozum.hpp"

// (void)... satırlarını kendi kodunu yazınca sil.

std::uint16_t oku_u16_le(const std::uint8_t* p) {
    (void)p;
    // TODO: p[0] | (p[1] << 8)
    return 0;
}

std::int16_t oku_i16_le(const std::uint8_t* p) {
    (void)p;
    // TODO: önce u16 oku, sonra static_cast<std::int16_t>
    return 0;
}

std::uint32_t oku_u32_le(const std::uint8_t* p) {
    (void)p;
    // TODO: kaydırmadan önce her baytı uint32_t'ye çevir!
    return 0;
}

std::uint32_t oku_u32_be(const std::uint8_t* p) {
    (void)p;
    // TODO
    return 0;
}

void yaz_u16_le(std::uint8_t* p, std::uint16_t deger) {
    (void)p;
    (void)deger;
    // TODO
}

void yaz_u32_le(std::uint8_t* p, std::uint32_t deger) {
    (void)p;
    (void)deger;
    // TODO
}

std::uint16_t crc16_ccitt(const std::uint8_t* veri, std::size_t n) {
    (void)veri;
    (void)n;
    // TODO: crc = 0xFFFF; her bayt: crc ^= bayt << 8; 8 kez: üst bit 1 ise (crc << 1) ^ 0x1021, değilse crc << 1
    return 0;
}

std::vector<std::uint8_t> paket_yap(const Telemetri& t) {
    (void)t;
    // TODO
    return {};
}

std::optional<Telemetri> paket_coz(const std::vector<std::uint8_t>& b) {
    (void)b;
    // TODO
    return std::nullopt;
}

std::size_t dolgu_bayti_sayisi() {
    // TODO: sizeof kullan
    return 999;
}
