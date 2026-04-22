#pragma once
#include <iostream>
#include <game/utils/bt/node.hpp>
#include <game/utils/stbeh/steeringbehaviours.hpp>
#include <game/utils/point3d.hpp>


struct BTActionFlee : BTNode {

    BTNodeStatus run(EntityContext_t& ectx) noexcept final {
        ectx.ai.debug = debug_;
        // Comprobar si nos hemos alejado lo suficiente
        if( ectx.ai.tdistance > ectx.ai.min_distance){
            // Parar el movimiento
            ectx.phy.a_linear = 0; 
            ectx.phy.v_angular = 0; 
            return BTNodeStatus::success;
        } 

        // Calcular movimiento
        auto st = STBEH::flee(ectx.phy, Point3D_t{ectx.ai.tx,ectx.ai.ty,ectx.ai.tz},ectx.ai.time2arrive, ectx.LM, ectx.LM.getComponent<CCollider>(ectx.entity).size);

        // Producir movimiento 
        ectx.phy.a_linear = st.lineal; 
        ectx.phy.v_angular = st.angular; 

        if (st == STBEH::Steer_t{}) {
            return BTNodeStatus::success;
        }

        // Mientras estoy huyendo
        return BTNodeStatus::running;
    }
private:
    AIComponent::DebugInfo debug_ {"Flee", 0, 196, 207, 255};
};