#pragma once
#include <game/utils/bt/node.hpp>
#include <game/utils/stbeh/steeringbehaviours.hpp>
#include <initializer_list>

struct BTActionPatrol : BTNode {
    using iterator = Path_t::iterator;

    BTActionPatrol(std::vector<Point3D_t> l) : ruta{l} {}

    void resetPatrol() { pathIt = ruta.begin(); }

    BTNodeStatus run(EntityContext_t& ectx) noexcept final {
        ectx.ai.debug = debug_;
        
        auto& pfComponent = ectx.LM.getComponent<CPathfinder>(ectx.entity);

        // Si no hay path actual, salir
        if (pfComponent.path.empty() || pfComponent.achieved) {
            return BTNodeStatus::running;
        }

        // Obtener el punto actual del path
        if (pfComponent.currentPathIndex >= pfComponent.path.size()) {
            pfComponent.achieved = true;
            pfComponent.path.clear(); // por si acaso
            return BTNodeStatus::success;
        }

        Point3D_t point = pfComponent.path[pfComponent.currentPathIndex];

        auto st = STBEH::arrive(ectx.phy, point, ectx.ai.time2arrive, ectx.ai.arrivalRadius);

        // Aplicar steering
        ectx.phy.a_linear = st.lineal;
        ectx.phy.v_angular = st.angular;

        if ( st == STBEH::Steer_t{} ) {
            ectx.phy.a_linear = 0;
            ectx.phy.v_angular = 0;      
        }

        return BTNodeStatus::running;
    }


private:
    AIComponent::DebugInfo debug_ {"Patrol", 149, 14, 207, 255};
    Path_t ruta             {};
    iterator pathIt         { ruta.begin() };


};