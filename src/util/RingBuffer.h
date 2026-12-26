//
// Created by Nemesis Verstraete on 26/12/2026.
//

#pragma once
#include <vector>

namespace util {

// ring buffer with 256 entries
// Fuck bounds checking, let the pc do it with overflow and underflow
class RingBuffer {
public:
    explicit RingBuffer(std::size_t entrySize);

    template<typename T>
    T* getHeader(uint8_t index);
    void* getEntry(uint8_t index);
private:
    static constexpr uint16_t entries = UINT8_MAX + 1; // 256
    std::size_t entrySize;

    std::vector<std::byte> data;
};

}
