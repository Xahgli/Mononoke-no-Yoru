#pragma once
#include <game/utils/bt/node.hpp>
#include <vector>
#include <initializer_list>

struct BTNodeSelector : BTNode {
    using value_type     = BTNode*;
    using container_type = std::vector<value_type>;
    using init_list      = std::initializer_list<value_type>;
    using iterator       = container_type::iterator;

    BTNodeSelector(init_list l) : nodes{l} {}

    void resetSequence() { currentNodeIt = nodes.begin(); }

    BTNodeStatus run(EntityContext_t& ectx) noexcept final {
        // Comprobar si estamos al final de la sequencia
        if ( currentNodeIt == nodes.end() )
            resetSequence();
        // Ejecutar nodo y recibir su estado
        auto status = (*currentNodeIt)->run(ectx);
        switch (status) {
        case BTNodeStatus::success:    { resetSequence(); return BTNodeStatus::success;     }
        case BTNodeStatus::running: { return BTNodeStatus ::running; }
        case BTNodeStatus::fail: { 
            ++currentNodeIt;
            if (currentNodeIt == nodes.end()) { resetSequence(); return BTNodeStatus::fail; }               
            }
        }
        return BTNodeStatus::running;
    }

private:
    container_type  nodes         {};
    iterator        currentNodeIt { nodes.begin() };

};