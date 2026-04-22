#pragma once
#include <game/utils/bt/node.hpp>
#include <vector>
#include <initializer_list>

struct BTNodeParallel : BTNode {
    using value_type     = BTNode*;
    using container_type = std::vector<value_type>;
    using init_list      = std::initializer_list<value_type>;

    enum class ParallelPolicy {
        RequireAllSuccess,  // Todos deben terminar en success
        RequireOneSuccess   // Basta con que uno termine en success
    };

    BTNodeParallel(init_list l, ParallelPolicy p) : nodes{l}, policy{p} {}


    BTNodeStatus run(EntityContext_t& ectx) noexcept final {
        bool alldone = true;
        bool oneFail = false;
        bool oneSuccess = false;
        // ejecutar simultaneamente todos los nodos hijo
        for (auto child : nodes) {
            auto status = (*child).run(ectx);
            // Analizar el estado del nodo
            switch (status) {
                case BTNodeStatus::running: alldone = false; break;     // Si solo uno esta en ejecucion no podemos decir que hayan acabado todos
                case BTNodeStatus::fail: oneFail = true; break;         // Si solo uno falla no podremos devolver succes con RequireAllSuccess policy
                case BTNodeStatus::success: oneSuccess = true; break;   // Si solo uno tiene exito podemos devolver success con RequireOneSucces olicy
            }
        }
        // Comprobar si todos los nodos hijos han acabado
        if ( alldone ) {
            switch (policy) // en funcion de la politica devolveremos un estado u otro
            {
            case ParallelPolicy::RequireAllSuccess:
                if ( oneFail ) return BTNodeStatus::fail;
                else return BTNodeStatus::success;
        
            case ParallelPolicy::RequireOneSuccess:
                if (oneSuccess) return BTNodeStatus::success;
                else return BTNodeStatus::fail;
            }
        }
        return BTNodeStatus::running;
    }

private:
    container_type  nodes   {};
    ParallelPolicy policy   {};

};