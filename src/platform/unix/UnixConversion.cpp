//
// Created by Nemesis Verstraete on 25/12/2026.
//

#include "UnixConversion.h"

#include <sys/socket.h>

#include "Address.h"

namespace netium::unix {

int UnixConversion::mapAddressFamily(const AddressFamily family) {
    if (family == AddressFamily::IPV4) return AF_INET;
    return AF_INET6;
}

}
