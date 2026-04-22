#pragma once
#include <game/utils/bt/node.hpp>
#include <vector>
#include <initializer_list>

struct BTNodeTimeout : BTNode {    

    BTNodeTimeout(BTNode* n,float t) : son{n}, max_time{t} {}

    void resetTime() { elapsed_time = 0; }


    BTNodeStatus run(EntityContext_t& ectx) noexcept final {
        // Comprobar si el nodo hijo no es null
        if ( son == nullptr ) return BTNodeStatus::fail;

        // Comprobar si hemos superado el tiempo limite
        if ( (elapsed_time += ectx.dt) >= max_time ) {
            resetTime();
            return BTNodeStatus::fail;
        }

        return (*son).run(ectx);
       
        
    }

private:
    BTNode* son{};
    float elapsed_time{0}, max_time{0};

};