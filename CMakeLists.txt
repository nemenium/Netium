cmake_minimum_required(VERSION 4.2)
project(Netium)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(.)
include_directories(include)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

add_library(Netium STATIC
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
        src/Udp.cpp
        src/platform/unix/UnixTcp.cpp
        src/platform/unix/UnixTcp.h
        include/Status.h
        src/platform/unix/UnixUdp.cpp
        src/platform/unix/UnixUdp.h
        src/platform/unix/Unix.h
        src/platform/Rudp.h
        src/platform/unix/UnixRudp.cpp
        src/platform/unix/UnixRudp.h
        src/util/RingBuffer.cpp
        src/util/RingBuffer.h
)

target_include_directories(Netium PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

enable_testing()

add_subdirectory(sandbox)