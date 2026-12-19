//
// Created by Nemesis Verstraete on 19/12/2026.
//

#include "Address.h"

#include <format>
#include <vector>
#include <ranges>
#include <string>

namespace netium {

Address::Address(IPV4 ipv4, const Port port) : ip(ipv4), port(port) {}

Address::Address(IPV6 ipv6, const Port port) : ip(ipv6), port(port) {}

std::optional<Address> Address::resolve(std::string domainName, Port port) {
}

template<typename First, typename... Args>
void ipToString(std::string& string, const First& first, const Args&... args) {
    string = std::to_string(first);
    ((string += "." + std::to_string(args)), ...);
}

std::string Address::toString() const {
    std::string string;
    ip.visit([&string](const auto& ip) { std::apply([&string](auto... byte) {
        ipToString(string, byte...);
    }, ip); });
    return std::move(string);
}

AddressFamily Address::getAddressFamily() const {
    return ip.index() ? AddressFamily::IPV6 : AddressFamily::IPV4;
}

}