//
// Created by Nemesis Verstraete on 19/12/2026.
//

#pragma once
#include "Address.h"
#include <span>
#include <vector>
#include <expected>
#include <memory>

#include "Status.h"

namespace netium {
enum class Status;

namespace unix {
class UnixUdpSocket;
}

class UdpSocket {
public:
    using Result = std::expected<UdpSocket, Status>;

    static Result create(const Address& address);
    static Result create();

    Status send(std::span<std::byte> data);
    ReceiveStatus receive(std::vector<std::byte>& data);
private:
    struct Impl {
        explicit Impl(const Address& address) : address(address) {}
        Impl() : address(std::nullopt) {}
        virtual ~Impl() = default;

        virtual Status send(std::span<const std::byte> data) = 0;
        virtual ReceiveStatus receive(std::vector<std::byte>& data) = 0;

        std::optional<Address> address;
    };
    std::shared_ptr<Impl> impl;

    explicit UdpSocket(std::shared_ptr<Impl> impl) : impl(std::move(impl)) {}

    friend class unix::UnixUdpSocket;
};

enum class RudpDeliveryMode : uint8_t {
    Sequenced,
    Unordered,
    Reliable,
    Unreliable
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
