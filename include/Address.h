//
// Created by Nemesis Verstraete on 19/12/2026.
//

#pragma once
#include <cstdint>
#include <optional>
#include <string>
#include <array>
#include <variant>

namespace netium {
enum class AddressFamily {
    IPV4,
    IPV6
};

using Port = std::uint16_t;
using IPV4 = std::array<uint8_t, 4>;
using IPV6 = std::array<uint8_t, 16>;

constexpr auto AnyIPV4 = IPV4{0, 0, 0, 0};
constexpr auto LoopbackIPV4 = IPV4{0, 0, 0, 0};

template<class... Ts>
struct AddressOverload : Ts... {
    using Ts::operator()...;
};
template<class... Ts>
AddressOverload(Ts...) -> AddressOverload<Ts...>;

class Address {
public:
    Address(IPV4 ipv4, Port port);
    Address(IPV6 ipv6, Port port);

    static IPV4 stringToIPv4(std::string_view string);

    static std::optional<Address> resolve(std::string domainName, Port port);

    [[nodiscard]] std::string toString() const;
    [[nodiscard]] AddressFamily getAddressFamily() const;
    [[nodiscard]] Port getPort() const { return port; }
    void setPort(Port port) { this-> port = port; }
    [[nodiscard]] std::variant<IPV4, IPV6> getIP() const { return ip; }
    void setIP(const std::variant<IPV4, IPV6> &ip);
private:
    std::variant<IPV4, IPV6> ip;
    Port port;
};

}
