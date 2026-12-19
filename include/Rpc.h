//
// Created by Nemesis Verstraete on 19/12/2026.
//

#pragma once
#include <any>
#include <functional>
#include <vector>

namespace netium {
class ISocket;

class Rpc {
public:
    Rpc(const Rpc& other) = delete;
    Rpc& operator=(const Rpc& other) = delete;



    template<typename Result, typename... Args>
    void addProcedure(std::function<void(Args...)> procedure);
private:
    class RpcResolver {
    public:
        template<typename Result, typename... Args>
        void call(uint32_t id, const Args&... args);

        template<typename Result, typename... Args>
        void addProcedure(std::function<Result(Args...)> procedure);
    private:
        struct Procedure {
            std::any procedure;
        };

        // id of the function equals its index in the vector
        std::vector<Procedure> procedures;
    };
    RpcResolver resolver;

    // Tracks RPC calls that returns something
    class RpcCallTracker {
    private:
        uint64_t counter = 0;
    };
    RpcCallTracker tracker;

    std::unique_ptr<uint64_t> counter;
};

}