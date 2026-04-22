#pragma once
#include <iostream>
#include <game/utils/bt/node.hpp>
#include <game/utils/stbeh/steeringbehaviours.hpp>
#include <game/utils/point3d.hpp>

struct BTActionFace : BTNode {
    explicit BTActionFace(float f = 1) : face_boost{f} { }

    Point3D_t targetPos(CPhysics const& target_phy, float dt){
        vec3D<float> futurePos = target_phy.position + (dt * target_phy.velocitys);
        return Point3D_t{futurePos.x(), futurePos.y(), futurePos.z()};
    }

    BTNodeStatus run(EntityContext_t& ectx) noexcept final {
        ectx.ai.debug = debug_;
        // Calcular movimiento
        auto& player = ectx.LM.getEntityByTag<TPlayer>();
        auto const& p = ectx.LM.getComponent<CPhysics>(player);

        Point3D_t target = targetPos(p, ectx.dt);

        auto st = STBEH::face(ectx.phy,target,0.1f);
        // Producir movimiento 
        ectx.phy.v_linear = 0; 
        ectx.phy.v_angular = st.angular * face_boost; 
        // Comprobar si hemos llegado
        if( std::abs(st.angular) <= 0.1f ) {
            return BTNodeStatus::success;
        } 

        // Mientras estoy girando
        return BTNodeStatus::running;
    }

private:
    AIComponent::DebugInfo debug_ {"AIM", 209, 30, 2, 255};
    float face_boost{1};
};