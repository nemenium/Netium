//
// Created by Nemesis Verstraete on 25/12/2026.
//

#include "UnixUdp.h"
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>

namespace netium::unix {

UnixUdpSocket::~UnixUdpSocket() {
    close(sock);
}

UnixUdpSocket::Expected UnixUdpSocket::create(const Address &address) {
    int sock, bindResult = -1;
    std::visit(AddressOverload{
        [&](const IPV4& ipv4) {
            sock = socket(AF_INET, SOCK_DGRAM, 0);
            if (sock < 0) return;

            const sockaddr_in addr{
                .sin_family = AF_INET,
                .sin_port = htons(address.getPort()),
                .sin_addr = { std::bit_cast<in_addr>(ipv4) }
            };

            bindResult = bind(sock, reinterpret_cast<const sockaddr*>(&addr), sizeof(addr));
        }, [&] (const IPV6& ipv6) {
            sock = socket(AF_INET6, SOCK_DGRAM, 0);
            if (sock < 0) return;

            const sockaddr_in6 addr6{
                .sin6_family = AF_INET6,
                .sin6_port = htons(address.getPort()),
                .sin6_addr = { std::bit_cast<in6_addr>(ipv6) }
            };

            bindResult = bind(sock, reinterpret_cast<const sockaddr*>(&addr6), sizeof(addr6));
        }
    }, address.getIP());

    if (bindResult < 0 || sock < 0) {
        close(sock);
    }

    return std::make_shared<UnixUdpSocket>(sock, address);
}

Status UnixUdpSocket::send(const std::span<const std::byte> data) {
    if (!address.has_value()) return Status::InvalidAddress;

    while (true) {
        ssize_t result = 0;
        std::visit(AddressOverload{
            [&](const IPV4& ipv4) {
                const sockaddr_in addr{
                    .sin_family = AF_INET,
                    .sin_port = htons(address->getPort()),
                    .sin_addr = std::bit_cast<in_addr>(ipv4)
                };

                result = sendto(sock, data.data(), data.size(), 0,
                    reinterpret_cast<const sockaddr*>(&addr), sizeof(addr));
            }, [&](const IPV6& ipv6) {
                const sockaddr_in6 addr6{
                    .sin6_family = AF_INET6,
                    .sin6_port = htons(address->getPort()),
                    .sin6_addr = std::bit_cast<in6_addr>(ipv6)
                };

                result = sendto(sock, data.data(), data.size(), 0, reinterpret_cast<const sockaddr*>(&addr6), sizeof(addr6));
            }
        }, address->getIP());

        if (result == 0) return Status::Success;

        if (errno == EINTR) continue; // system interrupt, try again

        if (errno == EMSGSIZE) return Status::MessageTooLong;
        if (errno == ECONNREFUSED) return Status::ConnectionRefused;
        if (errno == EHOSTUNREACH || errno == ENETUNREACH) return Status::HostUnreachable;
        if (errno == EAGAIN || errno == EWOULDBLOCK) return Status::SendBufferFull;
        return Status::SendingFailed;
    }
}

ReceiveStatus UnixUdpSocket::receive(std::vector<std::byte> &data) {
    sockaddr_in addr{};
    socklen_t len = sizeof(addr);
    const ssize_t receivedBytes = recvfrom(sock, data.data(), data.size(), 0, reinterpret_cast<sockaddr*>(&addr), &len);

    if (receivedBytes >= 0) {
        address.emplace(std::bit_cast<IPV4>(addr.sin_addr), ntohs(addr.sin_port));
        return Status::Success;
    }

    return Status::ReceivingFailed;
    // error handling when
}

}