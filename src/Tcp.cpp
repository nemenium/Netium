//
// Created by Nemesis Verstraete on 19/12/2026.
//

#include "Tcp.h"

#include "Status.h"
#include "Netium.h"
#include "platform/unix/UnixTcp.h"

#include "platform/unix/Unix.h"


namespace netium {

TcpStream::Result TcpStream::create(const Address &address) {
#if defined(HAS_POSIX)
    auto result = unix::UnixTcpStream::create(address);
    if (!result.has_value()) {
        return std::unexpected(result.error());
    }
    return TcpStream(std::move(*result), address);
#else
    // windows
#endif
}

Status TcpStream::send(const std::span<const std::byte> data) const {
    return impl->send(data);
}

Status TcpStream::send(std::string_view view) const {
    return impl->send(std::as_bytes(std::span{view}));
}

ReceiveStatus TcpStream::receive(std::vector<std::byte> &buffer) const {
    return impl->receive(buffer);
}

TcpListener::Result TcpListener::create(const Port port) {
#if defined(HAS_POSIX)
    auto result = unix::UnixTcpListener::create(port);
    if (!result.has_value()) {
        return std::unexpected(result.error());
    }
    return TcpListener(std::move(*result));
#else
    // windows
#endif
}

void TcpListener::listen(uint32_t backlog) const {
    impl->listen(backlog);
}

void TcpListener::setNonBlocking() {
    if (blocking) {
        blocking = false;
        impl->setNonBlocking();
    }
}

void TcpListener::setBlocking() {
    if (!blocking) {
        blocking = true;
        impl->setBlocking();
    }
}

TcpListener::StreamResult TcpListener::accept() const {
    auto result = impl->accept();
    if (!result.has_value()) {
        return std::unexpected(result.error());
    }
    return TcpStream(std::move(result->first), result->second);
}

}