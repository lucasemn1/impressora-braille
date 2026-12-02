//
// Created by Lucas Nóbrega on 28/11/26.
//

#ifndef UNTITLED1_NETWORKCONFIG_H
#define UNTITLED1_NETWORKCONFIG_H

#include <cstdint>
#include <cstddef>

#ifndef WIFI_SSID
#define WIFI_SSID ""
#endif

#ifndef WIFI_PASSWORD
#define WIFI_PASSWORD ""
#endif

namespace NetworkConfig {
    constexpr char STA_SSID[] = WIFI_SSID;
    constexpr char STA_PASSWORD[] = WIFI_PASSWORD;

    constexpr bool USE_ACCESS_POINT = sizeof(STA_SSID) <= 1;

    constexpr char AP_SSID[] = "ImpressoraBraille";
    constexpr char AP_PASSWORD[] = "braille123";

    constexpr uint32_t STA_TIMEOUT_MS = 20000;

    constexpr uint16_t HTTP_PORT = 80;

    constexpr size_t MAX_PAYLOAD_BYTES = 96 * 1024;
}

#endif //UNTITLED1_NETWORKCONFIG_H
