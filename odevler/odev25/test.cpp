#include <cstring>
#include <string>

#include "cozum.hpp"
#include "kontrol.hpp"

using B = std::vector<std::uint8_t>;

int main() {
    kontrol::baslik("endianness");
    const B a = {0x34, 0x12, 0x78, 0x56};
    KONTROL_ESIT(0x1234, oku_u16_le(a.data()));
    KONTROL_ESIT(0x56781234u, oku_u32_le(a.data()));
    KONTROL_ESIT(0x34127856u, oku_u32_be(a.data()));
    const B neg = {0x6A, 0xFF};
    KONTROL_ESIT(-150, oku_i16_le(neg.data()));
    KONTROL_ESIT(0xFF6A, oku_u16_le(neg.data()));
    const B yuksek = {0xFF, 0xFF, 0xFF, 0xFF};
    KONTROL_ESIT(0xFFFFFFFFu, oku_u32_le(yuksek.data()));   // (p[3] << 24) int'te taşmasın
    std::uint8_t y[4] = {};
    yaz_u32_le(y, 0xA1B2C3D4u);
    KONTROL(y[0] == 0xD4 && y[1] == 0xC3 && y[2] == 0xB2 && y[3] == 0xA1);
    yaz_u16_le(y, 0xBEEF);
    KONTROL(y[0] == 0xEF && y[1] == 0xBE);

    kontrol::baslik("CRC-16/CCITT-FALSE");
    const std::string k = "123456789";
    KONTROL_ESIT(0x29B1, crc16_ccitt(reinterpret_cast<const std::uint8_t*>(k.data()), k.size()));
    KONTROL_ESIT(0xFFFF, crc16_ccitt(nullptr, 0));

    kontrol::baslik("paket yap");
    const Telemetri t{0x1234, -150, 123456789u};
    const B beklenen = {0xAA, 0x55, 0x34, 0x12, 0x6A, 0xFF, 0x15, 0xCD, 0x5B, 0x07, 0x44, 0xCD};
    const B p = paket_yap(t);
    KONTROL_ESIT(PAKET_BOYU, p.size());
    KONTROL(p == beklenen);

    kontrol::baslik("paket çöz");
    const auto c = paket_coz(beklenen);
    KONTROL(c.has_value());
    if (c) {
        KONTROL_ESIT(0x1234, c->kimlik);
        KONTROL_ESIT(-150, c->irtifa_dm);
        KONTROL_ESIT(123456789u, c->zaman_ms);
    }
    const Telemetri u{65535, -32768, 0xFFFFFFFFu};        // uç değerler gidip gelsin
    const auto g = paket_coz(paket_yap(u));
    KONTROL(g && g->kimlik == 65535 && g->irtifa_dm == -32768 && g->zaman_ms == 0xFFFFFFFFu);

    kontrol::baslik("bozuk paketler reddedilir");
    B bozuk = beklenen;
    bozuk[5] ^= 0x01;                                      // tek bit hatası
    KONTROL(!paket_coz(bozuk).has_value());
    B senkron = beklenen;
    senkron[0] = 0xAB;
    KONTROL(!paket_coz(senkron).has_value());
    B kisa(beklenen.begin(), beklenen.end() - 1);
    KONTROL(!paket_coz(kisa).has_value());
    KONTROL(!paket_coz({}).has_value());

    kontrol::baslik("dolgu");
    KONTROL_ESIT(std::size_t{3}, dolgu_bayti_sayisi());   // 1 + 4 = 5 ama sizeof 8

    return kontrol::sonuc();
}
