//
// Created by Nemesis Verstraete on 25/12/2026.
//

#pragma once

namespace netium {

enum class Status {
    Success,
    CreationFailed,
    NoIncomingConnections,
    SocketWasClosed,
    ListeningFailed,
    SendingFailed,
    NoDataAvailable,
    ConnectionClosed,
    Timeout,
    ReceivingFailed,
    InvalidAddress,
    MessageTooLong,
    ConnectionRefused,
    HostUnreachable,
    SendBufferFull
};

struct ReceiveStatus {
    Status status;
    std::size_t bytes;

    ReceiveStatus(const std::size_t bytes) : status(Status::Success), bytes(bytes) {}
    ReceiveStatus(const Status status) : status(status), bytes(0) {}
};

}