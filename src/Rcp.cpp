//
// Created by Nemesis Verstraete on 19/12/2026.
//

#include "Rpc.h"

namespace netium {

template<typename Result, typename ... Args>
void Rpc::addProcedure(std::function<Result(Args...)> procedure) {
}

template<typename Result, typename ... Args>
void Rpc::RpcResolver::call(uint32_t id, const Args &...args) {
}

template<typename Result, typename ... Args>
void Rpc::RpcResolver::addProcedure(std::function<Result(Args...)> procedure) {
}

}