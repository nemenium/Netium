//
// Created by Nemesis Verstraete on 19/12/2026.
//

#include "Tcp.h"

#include "Error.h"
#include "Netium.h"
#include "platform/unix/UnixTcp.h"

#if defined(__has_include) && __has_include(<unistd.h>)

    #include <unistd.h>
    #if defined(_POSIX_VERSION)
        #define HAS_POSIX
    #endif

#endif


namespace netium {

TcpStream::Result TcpStream::create(const Address &address) {
#if defined(HAS_POSIX)
    auto result = unix::UnixTcpStream::create(address);
    if (!result.has_value()) {
        return std::unexpected(Error::CreationFailed);
    }
    return TcpStream(std::move(*result), address);
#else
    // windows
#endif
}

void TcpStream::send(const std::span<const std::byte> data) const {
    impl->send(data);
}

void TcpStream::send(std::string_view view) const {
    impl->send(std::as_bytes(std::span{view}));
}

std::size_t TcpStream::receive(std::vector<std::byte> &buffer) const {
    return impl->receive(buffer);
}

TcpListener::Result TcpListener::create(const Port port) {
#if defined(HAS_POSIX)
    auto result = unix::UnixTcpListener::create(port);
    if (!result.has_value()) return std::unexpected(Error::CreationFailed);
    return TcpListener(std::move(*result));
#else
    // windows
#endif
}

void TcpListener::listen() const {
    impl->listen();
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