//
// Created by Lucas Nóbrega on 28/11/26.
//

#ifndef UNTITLED1_NETWORKCONFIG_H
#define UNTITLED1_NETWORKCONFIG_H

#include <cstdint>
#include <cstddef>

namespace NetworkConfig {
    constexpr bool USE_ACCESS_POINT = true;

    constexpr char AP_SSID[] = "ImpressoraBraille";
    constexpr char AP_PASSWORD[] = "braille123";

    constexpr char STA_SSID[] = "";
    constexpr char STA_PASSWORD[] = "";
    constexpr uint32_t STA_TIMEOUT_MS = 20000;

    constexpr uint16_t HTTP_PORT = 80;

    constexpr size_t MAX_PAYLOAD_BYTES = 96 * 1024;
}

#endif //UNTITLED1_NETWORKCONFIG_H
