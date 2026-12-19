//
// Created by Nemesis Verstraete on 19/12/2026.
//

#pragma once
#include "Address.h"

#include <span>
#include <vector>

namespace netium {

class TcpStream {
public:
    explicit TcpStream(const Address& address);

    void send(std::span<std::byte> data);
    void send(std::string_view view);

    std::size_t receive(std::vector<std::byte>& buffer);

    [[nodiscard]] const Address& getAddress() const { return address; }
private:
    Address address;
};

class TcpListener {
public:
    explicit TcpListener(Port port);

    void listen();
    TcpStream accept();

    // Non-blocking accept.
    std::optional<TcpStream> immediateAccept();
private:
    Port port;
};

}
