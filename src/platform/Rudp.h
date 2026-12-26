//
// Created by Nemesis Verstraete on 25/12/2026.
//

#pragma once
#include <cstdint>

namespace netium {

enum class RudpPacketType : uint8_t {
    Data = 1,
    Ack = 1 << 1,
    Syn = 1 << 2,
    Fin = 1 << 3,
};

struct RudpHeader {
    uint16_t sequenceNumber;
    uint16_t acknowledgmentNumber;
    uint16_t acknowledgmentBitfield;
    uint8_t type; // combination of PacketType and DeliveryMode
    uint8_t channel;
};

}