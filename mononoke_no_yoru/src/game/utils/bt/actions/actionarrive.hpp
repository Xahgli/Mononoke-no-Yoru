#pragma once
#include <iostream>
#include <game/utils/bt/node.hpp>
#include <game/utils/stbeh/steeringbehaviours.hpp>
#include <game/utils/point3d.hpp>

struct BTActionArrive : BTNode {
    BTActionArrive(Point3D_t w) : where{w} {}

    BTNodeStatus run(EntityContext_t& ectx) noexcept final {
        
        // Calcular movimiento
        auto st = STBEH::arrive(ectx.phy, where, ectx.ai.time2arrive, ectx.ai.arrivalRadius);
        // Producir movimiento 
        ectx.phy.a_linear = st.lineal; 
        ectx.phy.v_angular = st.angular; 

        // Comprobar si hemos llegado
        if( st == STBEH::Steer_t{}) return BTNodeStatus::success;

        // Mientras estoy llegando
        return BTNodeStatus::running;
    }
private:
    Point3D_t where {};
};