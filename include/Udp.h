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
class UnixRudpListener;
class UnixRudpStream;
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

// rudp

enum class RudpDeliveryMode : uint8_t {
    Sequenced = 1 << 4,
    Unordered = 1 << 5,
    Reliable = 1 << 6,
    Unreliable = 1 << 7
};

class RudpStream {
public:
    using Result = std::expected<RudpStream, Status>;
    static Result create(const Address& address);

    Status send(RudpDeliveryMode deliveryMode, std::span<const std::byte> data);
    [[nodiscard]] ReceiveStatus receive(std::vector<std::byte>& data);
private:
    struct Impl {
        virtual ~Impl() = default;
        explicit Impl(const Address& address) : address(address) {}

        virtual Status send(RudpDeliveryMode deliveryMode, std::span<const std::byte> data) = 0;
        virtual ReceiveStatus receive(std::vector<std::byte>& data) = 0;

        Address address;
    };
    std::shared_ptr<Impl> impl;

    explicit RudpStream(std::shared_ptr<Impl> impl) : impl(std::move(impl)) {}

    friend class unix::UnixRudpStream;
};

class RudpListener {
public:
    explicit RudpListener(Port port);

    Status listen(uint32_t backlog = 5);

    using StreamResult = std::expected<RudpStream, Status>;
    [[nodiscard]] StreamResult accept();

    [[nodiscard]] Port getPort() const { return impl->port; }
private:
    struct Impl {
        virtual ~Impl() = default;
        explicit Impl(const Port port) : port(port) {}

        using StreamResult = std::expected<std::shared_ptr<RudpStream>, Status>;
        virtual Status listen(uint32_t backlog) = 0;
        virtual StreamResult accept() = 0;

        Port port;
    };
    std::shared_ptr<Impl> impl;

    explicit RudpListener(std::shared_ptr<Impl> impl) : impl(std::move(impl)) {}

    friend class unix::UnixRudpListener;
};

}