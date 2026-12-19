//
// Created by Nemesis Verstraete on 19/12/2026.
//

#include "Rpc.h"

namespace netium {
template<typename ... Args>
void Rpc::addProcedure(std::function<void(Args...)> procedure) {

}

template<typename ... Args>
void Rpc::RpcResolver::call(const uint32_t id, const Args &...args) {
    if (id >= procedures.size()) return; // id isn't correct

    const auto* procedure = std::any_cast<std::function<void(Args...)>>(&procedures[id]);

    if (procedure && *procedure) { // function parameters match
        (*procedure)(args...);
    }
}

template<typename ... Args>
void Rpc::RpcResolver::addProcedure(std::function<void(Args...)> procedure) {
    procedures.push_back({procedure});
}

}