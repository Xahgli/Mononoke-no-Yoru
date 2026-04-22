#pragma once
#include <game/utils/bt/node.hpp>
#include <vector>
#include <initializer_list>

struct BTNodeRepeater : BTNode {    

    BTNodeRepeater(BTNode* n,std::size_t r) : son{n}, max_repeater{r} {}

    void resetCount() { counter = 0; }


    BTNodeStatus run(EntityContext_t& ectx) noexcept final {
        // Comprobar si el nodo hijo no es null
        if ( son == nullptr ) return BTNodeStatus::fail;

        if ( counter == max_repeater ) {
            resetCount();
            return BTNodeStatus::success;
        }
        // ejecutar el nodo hijo pasandole el contexto
        auto status = (*son).run(ectx);
        
        if ( status == BTNodeStatus::success || status == BTNodeStatus::fail ) counter++;

        return BTNodeStatus::running;

        
        
    }

private:
    BTNode* son{};
    std::size_t counter{0}, max_repeater{0};

};