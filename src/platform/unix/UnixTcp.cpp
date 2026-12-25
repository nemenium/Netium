//
// Created by Nemesis Verstraete on 24/12/2026.
//

#include "UnixTcp.h"

#include "Error.h"
#include "sys/socket.h"
#include "arpa/inet.h"
#include "unistd.h"
#include "fcntl.h"
#include "UnixConversion.h"

namespace netium::unix {

UnixTcpStream::~UnixTcpStream() {
    close(sock);
}

template<class... Ts>
struct overload : Ts... {
    using Ts::operator()...;
};
template<class... Ts>
overload(Ts...) -> overload<Ts...>;

UnixTcpStream::Result UnixTcpStream::create(const Address &address) {
    const int sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0) {
        return std::nullopt;
    }

    int result = 0;
    std::visit(overload{
        [&] (const IPV4& ipv4) {
            sockaddr_in addr{
                .sin_family = AF_INET,
                .sin_port = htons(address.getPort()),
                .sin_addr = { std::bit_cast<uint32_t>(ipv4) }
            };
            result = connect(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
        }, [&] (const IPV6& ipv6) {
            sockaddr_in6 addr6{
                .sin6_family = AF_INET6,
                .sin6_port = htons(address.getPort()),
                .sin6_addr = std::bit_cast<in6_addr>(ipv6)
            };
            result = connect(sock, reinterpret_cast<sockaddr*>(&addr6), sizeof(addr6));
        }
    }, address.getIP());

    if (result != 0) {
        close(sock);
        return std::nullopt;
    }

    return std::make_shared<UnixTcpStream>(sock);
}

void UnixTcpStream::send(const std::span<const std::byte> data) {
    ssize_t bytesSend = 0;
    do {
        bytesSend = ::send(sock, data.data(), data.size(), MSG_NOSIGNAL);
        if (bytesSend < 0) {
            if (errno == EINTR) continue; // try again by interrupt
            return; // send failed
        }
        if (bytesSend == 0) return; // socket closed
    }
    while (bytesSend <= 0);
}

std::size_t UnixTcpStream::receive(std::vector<std::byte> &buffer) {
    while (true) {
        const ssize_t bytesRead = read(sock, buffer.data(), buffer.size());

        if (bytesRead >= 0) return static_cast<std::size_t>(bytesRead);

        if (errno == EINTR) continue; // try again by interrupt

        return 0; // client disconnected or other error
    }
}

UnixTcpListener::~UnixTcpListener() {
    close(sock);
}

UnixTcpListener::Result UnixTcpListener::create(Port port) {
    // creating socket
    const int sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0) {
        return std::nullopt;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;

    // binding
    if (bind(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        close(sock);
    }

    return std::make_shared<UnixTcpListener>(sock, port);
}

void UnixTcpListener::listen() {
    ::listen(sock, 1); // listen until one incoming connection
}

void UnixTcpListener::setNonBlocking() {
    const int flags = fcntl(sock, F_GETFL, 0);
    fcntl(sock, F_SETFL, flags | O_NONBLOCK);
}

void UnixTcpListener::setBlocking() {
    const int flags = fcntl(sock, F_GETFL, 0);
    fcntl(sock, F_SETFL, flags & ~O_NONBLOCK);
}

TcpListener::Impl::StreamResult UnixTcpListener::accept() {
    sockaddr_storage clientAddr{};
    socklen_t length = sizeof(clientAddr);
    int clientSocket = ::accept(sock, reinterpret_cast<sockaddr*>(&clientAddr), &length);


    if (clientSocket < 0) {
        if (errno == EAGAIN || errno == EWOULDBLOCK) {
            return std::unexpected(Error::NoIncomingConnections);
        }
        return std::unexpected(Error::CreationFailed);
    }
    auto stream = std::make_shared<UnixTcpStream>(clientSocket);

    if (clientAddr.ss_family == AF_INET) {
        const auto* s = reinterpret_cast<const sockaddr_in*>(&clientAddr);
        auto address = Address(std::bit_cast<IPV4>(s->sin_addr.s_addr), ntohs(s->sin_port));
        return std::pair{std::move(stream), address};
    }

    if (clientAddr.ss_family == AF_INET6) {
        const auto* s6 = reinterpret_cast<const sockaddr_in6*>(&clientAddr);
        auto address = Address(std::bit_cast<IPV6>(s6->sin6_addr.__u6_addr), ntohs(s6->sin6_port));
        return std::pair{std::move(stream), address};
    }

    return std::unexpected(Error::CreationFailed);
}

}