//
// Created by Nemesis Verstraete on 26/12/2026.
//

#pragma once

#include <expected>
#include <memory>

#include "Address.h"
#include "Udp.h"
#include "src/util/RingBuffer.h"

namespace netium::unix {

class UnixRudpStream : public RudpStream::Impl {
public:
    explicit UnixRudpStream(int sock);
    ~UnixRudpStream() override;

    Status send(RudpDeliveryMode deliveryMode, std::span<const std::byte> data) override;

    ReceiveStatus receive(std::vector<std::byte> &data) override;
private:
    int sock;

    struct TransmissionContext {
        uint16_t sequenceNumber;
    };
    TransmissionContext context;

    util::RingBuffer buffer;
};

class UnixRudpListener : public RudpListener::Impl {
public:
    explicit UnixRudpListener(int sock);
    ~UnixRudpListener() override;

    using Result = std::expected<std::shared_ptr<UnixRudpListener>, Status>;
    static Result create(Port port);

    Status listen(uint32_t backlog) override;
    StreamResult accept() override;
private:
    int sock;
};

}