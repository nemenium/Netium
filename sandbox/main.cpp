//
// Created by Nemesis Verstraete on 19/12/2026.
//

#include <Netium.h>
#include <ostream>

#define SERVER true

using namespace netium;

inline void server() {
    auto listener = TcpListener(8080);
    auto tcpStream = listener.accept();

    std::vector<std::byte> buffer(1024);

    const std::size_t bytesRead = tcpStream.receive(buffer);

    std::string message(reinterpret_cast<const char*>(buffer.data()), bytesRead);
    std::println("Received '{}' from {}.", message, tcpStream.getAddress().toString());
}

inline void client() {
    const auto address = Address(IPV4{192, 186, 1, 1}, 8080);

    auto tcpStream = TcpStream(address);

    constexpr std::string message = "Hey server, good day!";
    tcpStream.send(message);
}

int main() {
#if SERVER
    server();
#else
    client();
#endif

    return 0;
}