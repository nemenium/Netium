//
// Created by Nemesis Verstraete on 24/12/2026.
//

#pragma once
#include <expected>

#include "Tcp.h"

namespace netium::unix {

class UnixTcpStream : public TcpStream::Impl {
public:
    explicit UnixTcpStream(const int sock) : sock(sock) {}
    ~UnixTcpStream() override;

    using Result = std::optional<std::shared_ptr<UnixTcpStream>>;
    static Result create(const Address& address);

    void send(std::span<const std::byte> data) override;

    std::size_t receive(std::vector<std::byte> &buffer) override;
private:
    int sock;
};

class UnixTcpListener : public TcpListener::Impl {
public:
    explicit UnixTcpListener(const int sock, const Port port) : Impl(port), sock(sock) {}
    ~UnixTcpListener() override;

    using Result = std::optional<std::shared_ptr<UnixTcpListener>>;
    static Result create(Port port);

    void listen() override;

    void setNonBlocking() override;
    void setBlocking() override;

    StreamResult accept() override;
private:
    int sock;
};

}