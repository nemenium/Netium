//
// Created by Nemesis Verstraete on 26/12/2026.
//

#include "RingBuffer.h"

#include <new>

namespace util {

RingBuffer::RingBuffer(const std::size_t entrySize) : entrySize(entrySize){
    data.resize(entrySize * entries);
}

template<typename T>
T* RingBuffer::getHeader(const uint8_t index) {
    return std::launder(reinterpret_cast<T*>(&data[index * entrySize]));
}

void * RingBuffer::getEntry(const uint8_t index) {
    return &data[index * entrySize];
}

}
