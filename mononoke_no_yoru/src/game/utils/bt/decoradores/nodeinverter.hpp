#pragma once
#include <game/utils/bt/node.hpp>


struct BTNodeInverter : BTNode {    

    BTNodeInverter(BTNode* n) : son{n} {}


    BTNodeStatus run(EntityContext_t& ectx) noexcept final {
        // Comprobar si el nodo hijo no es null
        if ( son == nullptr ) return BTNodeStatus::fail;
        // ejecutar el nodo hijo pasandole el contexto
        auto status = (*son).run(ectx);
        // analizar el resultado, en caso de Success/fail, invertir resultado
        switch (status)
        {
        case BTNodeStatus::success: return BTNodeStatus::fail;

        case BTNodeStatus::fail: return BTNodeStatus::success;

        case BTNodeStatus::running: return BTNodeStatus::running;
        
        }
        // Por defecto devolvemos running
        return BTNodeStatus::running;
        
    }

private:
    BTNode* son{};

};