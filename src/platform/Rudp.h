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
    Ping = 1 << 4
};

struct RudpHeader {
    uint16_t sequence;
    uint16_t ackNumber;
    uint16_t ackBitfield;
    RudpPacketType type; // -> uint8t
};

}