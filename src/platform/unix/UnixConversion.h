//
// Created by Nemesis Verstraete on 25/12/2026.
//

#pragma once

namespace netium {
enum class AddressFamily;
}

namespace netium::unix {

class UnixConversion {
public:
    static int mapAddressFamily(AddressFamily family);
};

}
