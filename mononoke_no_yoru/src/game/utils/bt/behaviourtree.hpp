#pragma once
#include <vector>
#include <memory>
#include "node.hpp"
#include <concepts>

template <typename T>
concept BTNodeType = std::derived_from<T , BTNode>; 


struct BehaviourTree{
    using value_type        = std::unique_ptr<BTNode, BTNode::Deleter>;
    using NodeStorage_t     = std::vector<value_type>;
    using MemoryStorage_t   = std::unique_ptr<std::byte[]>;
    explicit BehaviourTree(std::size_t bytes = 1024) : mem_size{bytes} {}

    BTNodeStatus run(EntityContext_t&& ectx) noexcept { return run(ectx); }
    BTNodeStatus run(EntityContext_t& ectx) noexcept {
        if ( nodes.size() > 0 )
            return nodes.back()->run(ectx);
        return BTNodeStatus::fail;
    }





    template <BTNodeType NodeType, typename... ParamTypes>
    NodeType& createNode(ParamTypes&&... params) {
        // Reservar memoria 
        ptr_reserved -= sizeof(NodeType);
        if (ptr_reserved < mem.get() ) {
            ptr_reserved += sizeof(NodeType);
            throw std::bad_alloc{};
        }

        // Crear nodo
        auto* pnode = new (ptr_reserved) NodeType{ std::forward<ParamTypes>(params)... };
        nodes.emplace_back( pnode );
        // Return node
        return *pnode;
    }

private:
    std::size_t     mem_size    {  1024 };
    MemoryStorage_t mem         { std::make_unique<std::byte[]>(mem_size) };
    std::byte*      ptr_reserved{ mem.get() + mem_size };
    NodeStorage_t   nodes       {};
};
