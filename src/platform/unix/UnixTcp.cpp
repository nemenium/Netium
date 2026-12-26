//
// Created by Nemesis Verstraete on 24/12/2026.
//

#include "UnixTcp.h"

#include "Status.h"
#include "sys/socket.h"
#include "arpa/inet.h"
#include "unistd.h"
#include "fcntl.h"

namespace netium::unix {

UnixTcpStream::~UnixTcpStream() {
    close(sock);
}

UnixTcpStream::Result UnixTcpStream::create(const Address &address) {
    const int sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0) {
        return std::unexpected(Status::CreationFailed);
    }

    int result = 0;
    std::visit(AddressOverload{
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
        return std::unexpected(Status::CreationFailed);
    }

    return std::make_shared<UnixTcpStream>(sock);
}

Status UnixTcpStream::send(const std::span<const std::byte> data) {
    while (true) {
        const ssize_t bytesSend = ::send(sock, data.data(), data.size(), MSG_NOSIGNAL);
        if (bytesSend < 0) {
            if (errno == EINTR) continue; // try again by interrupt
            return Status::SendingFailed; // send failed
        }
        if (bytesSend == 0) return Status::SocketWasClosed;
        return Status::Success;
    }
}

ReceiveStatus UnixTcpStream::receive(std::vector<std::byte> &buffer) {
    while (true) {
        const ssize_t bytesRead = read(sock, buffer.data(), buffer.size());

        if (bytesRead >= 0) return static_cast<std::size_t>(bytesRead);

        if (errno == EINTR) continue; // try again by interrupt

        if (errno == EAGAIN || errno == EWOULDBLOCK) return Status::NoDataAvailable;
        if (errno == ECONNRESET) return Status::ConnectionClosed;
        if (errno == ETIMEDOUT) return Status::Timeout;

        return Status::ReceivingFailed;
    }
}

UnixTcpListener::~UnixTcpListener() {
    close(sock);
}

UnixTcpListener::Result UnixTcpListener::create(Port port) {
    // creating socket
    const int sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0) {
        return std::unexpected(Status::CreationFailed);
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

Status UnixTcpListener::listen(const uint32_t backlog) {
    // listen until one incoming connection
    if (::listen(sock, static_cast<int>(backlog)) == 0) return Status::Success;
    return Status::ListeningFailed;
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
            return std::unexpected(Status::NoIncomingConnections);
        }
        return std::unexpected(Status::CreationFailed);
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

    return std::unexpected(Status::CreationFailed);
}

}