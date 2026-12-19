cmake_minimum_required(VERSION 4.2)
project(Netium)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(.)
include_directories(include)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

add_library(Netium SHARED
        include/Netium.h
        include/Address.h
        include/Address.h
        include/Address.h
        src/Address.cpp
        sandbox/main.cpp
        include/Rpc.h
        src/Rcp.cpp
        include/Tcp.h
        include/Udp.h
        src/Tcp.cpp
        src/Udp.cpp)
