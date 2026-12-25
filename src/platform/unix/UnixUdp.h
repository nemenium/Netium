//
// Created by Nemesis Verstraete on 25/12/2026.
//

#pragma once

#include "Udp.h"
#include <expected>
#include <memory>

#include "Status.h"

namespace netium {
enum class Status;
}

namespace netium::unix {

class UnixUdpSocket : public UdpSocket::Impl {
public:
    explicit UnixUdpSocket(const int sock, const Address& address) : Impl(address), sock(sock) {}
    ~UnixUdpSocket() override;

    using Expected = std::expected<std::shared_ptr<UnixUdpSocket>, Status>;
    static Expected create(const Address& address);

    Status send(std::span<const std::byte> data) override;

    ReceiveStatus receive(std::vector<std::byte> &data) override;
private:
    int sock;
};

}