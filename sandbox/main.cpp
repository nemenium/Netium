//
// Created by Nemesis Verstraete on 19/12/2026.
//

#include <Netium.h>
#include <ostream>

#include <cassert>
#include <iostream>

#define SERVER false

#define PORT 8080

using namespace netium;

inline void server() {
    auto listenerResult = TcpListener::create(PORT);
    assert(listenerResult.has_value());
    const auto listener = std::move(*listenerResult);
    listener.listen();

    auto streamResult = listener.accept();
    assert(streamResult.has_value());
    const auto stream = std::move(*streamResult);

    std::vector<std::byte> buffer(1024);

    const auto [status, bytesRead] = stream.receive(buffer);

    std::string message(reinterpret_cast<const char*>(buffer.data()), bytesRead);
    std::println("Received '{}' from {}.", message, stream.getAddress().toString());
}

inline void client() {
    std::string line;
    std::printf("Enter ip: ");
    std::fflush(stdout);
    std::getline(std::cin, line);

    auto ipv4 = Address::stringToIPv4(line);
    const auto address = Address(ipv4, PORT);

    auto streamResult = TcpStream::create(address);
    assert(streamResult.has_value());
    const auto stream = std::move(*streamResult);

    std::string message;
    std::printf("Enter message: ");
    std::fflush(stdout);
    std::getline(std::cin, message);

    auto status = stream.send(message);
    if (status != Status::Success) std::println("Failed to send message!");
}

int main() {

#if SERVER
    server();
#else
    client();
#endif

    return 0;
}