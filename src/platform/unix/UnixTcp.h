//
// Created by Nemesis Verstraete on 24/12/2026.
//

#pragma once
#include <expected>

#include "Status.h"
#include "Tcp.h"

namespace netium::unix {

class UnixTcpStream : public TcpStream::Impl {
public:
    explicit UnixTcpStream(const int sock) : sock(sock) {}
    ~UnixTcpStream() override;

    using Result = std::expected<std::shared_ptr<UnixTcpStream>, Status>;
    static Result create(const Address& address);

    Status send(std::span<const std::byte> data) override;

    ReceiveStatus receive(std::vector<std::byte> &buffer) override;
private:
    int sock;
};

class UnixTcpListener : public TcpListener::Impl {
public:
    explicit UnixTcpListener(const int sock, const Port port) : Impl(port), sock(sock) {}
    ~UnixTcpListener() override;

    using Result = std::expected<std::shared_ptr<UnixTcpListener>, Status>;
    static Result create(Port port);

    Status listen(uint32_t backlog) override;

    void setNonBlocking() override;
    void setBlocking() override;

    StreamResult accept() override;
private:
    int sock;
};

}