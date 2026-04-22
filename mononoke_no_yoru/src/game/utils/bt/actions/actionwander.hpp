#pragma once
#include <game/utils/bt/node.hpp>
#include <game/utils/stbeh/steeringbehaviours.hpp>

struct BTActionWander : BTNode {



    BTNodeStatus run(EntityContext_t& ectx) noexcept final {

        auto st = STBEH::wandering(ectx.phy,state,ectx.dt);
        ectx.ai.debug = debug_;

        // Producir movimiento
        ectx.phy.a_linear = 0;
        ectx.phy.v_angular = st.angular;

        return BTNodeStatus::running;
    }

    private:
        WanderState state {};
        AIComponent::DebugInfo debug_ {"Wander", 186, 115, 0, 255};
};