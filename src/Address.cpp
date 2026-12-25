//
// Created by Nemesis Verstraete on 19/12/2026.
//

#include "Address.h"

#include <format>
#include <vector>
#include <ranges>
#include <string>
#include <charconv>

namespace netium {

Address::Address(IPV4 ipv4, const Port port) : ip(ipv4), port(port) {}

Address::Address(IPV6 ipv6, const Port port) : ip(ipv6), port(port) {}

template<int length>
std::array<uint8_t, length> stringToIP(const std::string_view string) {
    std::array<uint8_t, length> ip{};
    int idx = 0;
    if (string.empty()) return ip;

    const char* begin = &string[0];
    for (int i = 0; i <= string.length(); i++) {
        if (idx >= length) break;

        const bool isEnd = i == string.length();
        if (isEnd || string[i] == '.') {
            const char* end = string.data() + i;
            uint8_t value = 0;
            auto [ptr, ec] = std::from_chars(begin, end, value);
            if (ec != std::errc{} || ptr != end) value = 0;
            if (!isEnd && string.length() > i + 1) begin = &string[i + 1];
            ip[idx++] = value;
        }
    }

    return ip;
}

IPV4 Address::stringToIPv4(const std::string_view string) {
    return stringToIP<4>(string);
}

std::optional<Address> Address::resolve(std::string domainName, Port port) {
}

template<typename First, typename... Args>
void ipToString(std::string& string, const First& first, const Args&... args) {
    string = std::to_string(first);
    ((string += "." + std::to_string(args)), ...);
}

std::string Address::toString() const {
    std::string string;
    std::visit([&string](const auto& addr) { std::apply([&string](auto... byte) {
        ipToString(string, byte...);
    }, addr); }, ip);
    return std::move(string);
}

AddressFamily Address::getAddressFamily() const {
    return ip.index() ? AddressFamily::IPV6 : AddressFamily::IPV4;
}

void Address::setIP(const std::variant<IPV4, IPV6> &ip) {
    this->ip = ip;
}

}