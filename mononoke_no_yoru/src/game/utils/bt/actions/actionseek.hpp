#pragma once
#include <game/utils/bt/node.hpp>
#include <game/utils/stbeh/steeringbehaviours.hpp>

struct BTActionSeek : BTNode {

    bool estaCerca(Point3D_t a, Point3D_t b, float tolerancia) {
        float dist = (fabs(a.x - b.x) + fabs(a.z - b.z));
        return dist <= tolerancia;
    }

    BTNodeStatus run(EntityContext_t& ectx) noexcept final {

        Point3D_t where { ectx.vis.lastHearPos.x(), 0, ectx.vis.lastHearPos.z() };
        ectx.ai.debug = debug_;
            // Calcular movimiento
            auto st = STBEH::seek(ectx.phy, where, ectx.ai.time2arrive);
            // Producir movimiento 
            ectx.phy.a_linear = st.lineal; 
            ectx.phy.v_angular = st.angular;

        if ( estaCerca(ectx.phy.position, where, 5.f ) ) return BTNodeStatus::success;

        // Mientras me acerco
        return BTNodeStatus::running;
    }

    private:
        AIComponent::DebugInfo debug_ {"Seek", 13, 16, 184, 255};

};