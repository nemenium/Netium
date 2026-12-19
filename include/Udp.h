//
// Created by Nemesis Verstraete on 19/12/2026.
//

#pragma once
#include "Address.h"
#include <span>
#include <vector>

namespace netium {

class UdpSocket {
public:
    explicit UdpSocket(const Address& address);

    void send(std::span<std::byte> data);
    void receive(std::vector<std::byte> data);
private:
    Address address;
};

class RudpListener {
public:
    explicit RudpListener(Port port);
private:
    Port port;
};

class RudpStream {
public:
    explicit RudpStream(const Address& address);
private:
    Address address;
};

}
