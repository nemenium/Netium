//
// Created by Nemesis Verstraete on 19/12/2026.
//

#pragma once
#include <expected>

#include "Address.h"

#include <span>
#include <vector>
#include <memory>

namespace netium {

enum class Error;

namespace unix {
class UnixTcpListener;
class UnixTcpStream;
}

class TcpStream {
public:
    using Result = std::expected<TcpStream, Error>;
    static Result create(const Address& address);

    void send(std::span<const std::byte> data) const;
    void send(std::string_view view) const;

    std::size_t receive(std::vector<std::byte>& buffer) const;

    [[nodiscard]] const Address& getAddress() const { return address; }
private:
    struct Impl {
        virtual ~Impl() = default;

        virtual void send(std::span<const std::byte> data) = 0;
        virtual std::size_t receive(std::vector<std::byte>& buffer) = 0;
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
    using Result = std::expected<TcpListener, Error>;
    static Result create(Port port);

    void listen() const;

    void setNonBlocking();
    void setBlocking();
    [[nodiscard]] bool getBlocking() const { return blocking; }

    using StreamResult = std::expected<TcpStream, Error>;
    [[nodiscard]] StreamResult accept() const;
private:
    struct Impl {
        explicit Impl(const Port port) : port(port) {}
        virtual ~Impl() = default;

        virtual void listen() = 0;

        using StreamResult = std::expected<std::pair<std::shared_ptr<TcpStream::Impl>, Address>, Error>;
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