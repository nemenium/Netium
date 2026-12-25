//
// Created by Nemesis Verstraete on 25/12/2026.
//

#pragma once

// check posix support

#if defined(__has_include) && __has_include(<unistd.h>)

    #include <unistd.h>
    #if defined(_POSIX_VERSION)
        #define HAS_POSIX
    #endif

#endif