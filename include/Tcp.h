//
// Created by Nemesis Verstraete on 19/12/2026.
//

#pragma once
#include <expected>

#include "Address.h"

#include <span>
#include <vector>
#include <memory>

#include "Status.h"

namespace netium {

namespace unix {
class UnixTcpListener;
class UnixTcpStream;
}

class TcpStream {
public:
    using Result = std::expected<TcpStream, Status>;
    static Result create(const Address& address);

    [[nodiscard]] Status send(std::span<const std::byte> data) const;
    [[nodiscard]] Status send(std::string_view view) const;

    ReceiveStatus receive(std::vector<std::byte>& buffer) const;

    [[nodiscard]] const Address& getAddress() const { return address; }
private:
    struct Impl {
        virtual ~Impl() = default;

        virtual Status send(std::span<const std::byte> data) = 0;
        virtual ReceiveStatus receive(std::vector<std::byte>& buffer) = 0;
    };
    std::shared_ptr<Impl> impl;

    explicit TcpStream(std::shared_ptr<Impl> impl, const Address &address) : impl(std::move(impl)), address(address) {}

    Address address;

    friend class TcpListener;
    friend class unix::UnixTcpStream;
    friend class unix::UnixTcpListener;
};

class TcpListener {
public:
    using Result = std::expected<TcpListener, Status>;
    static Result create(Port port);

    void listen(uint32_t backlog = 5) const;

    void setNonBlocking();
    void setBlocking();
    [[nodiscard]] bool getBlocking() const { return blocking; }

    using StreamResult = std::expected<TcpStream, Status>;
    [[nodiscard]] StreamResult accept() const;

    [[nodiscard]] Port getPort() const { return impl->port; }
private:
    struct Impl {
        explicit Impl(const Port port) : port(port) {}
        virtual ~Impl() = default;

        virtual Status listen(uint32_t backlog) = 0;

        using StreamResult = std::expected<std::pair<std::shared_ptr<TcpStream::Impl>, Address>, Status>;
        virtual StreamResult accept() = 0;
        virtual void setNonBlocking() = 0;
        virtual void setBlocking() = 0;

        Port port;
    };
    std::shared_ptr<Impl> impl;

    explicit TcpListener(std::shared_ptr<Impl> impl) : impl(std::move(impl)) {}

    bool blocking = true;

    friend class unix::UnixTcpListener;
};

}