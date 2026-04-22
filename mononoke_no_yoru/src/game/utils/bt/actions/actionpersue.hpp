#pragma once
#include <game/utils/bt/node.hpp>
#include <game/utils/stbeh/steeringbehaviours.hpp>

struct BTActionPersue : BTNode {
    BTNodeStatus run(EntityContext_t& ectx) noexcept final {

        auto target = ectx.LM.getEntityById(ectx.ai.teid);

        if ( !target ) return BTNodeStatus::fail;
        ectx.ai.debug = debug_;
        
        // Si entrmos en nuestra zona segura devolvemos success
        if ( ectx.ai.tdistance  <= ectx.ai.max_distance ){
            // Parar el movimiento
            ectx.phy.a_linear =  0; 
            ectx.phy.v_linear =  0; 
            ectx.phy.v_angular = 0;      
            return BTNodeStatus::success;
        } 

        auto const& tpy = ectx.LM.getComponent<CPhysics>(*target);

        // Calcular movimiento
        auto st = STBEH::persue(ectx.phy,tpy,ectx.ai.time2arrive);
        // Producir movimiento 
        ectx.phy.a_linear = st.lineal; 
        ectx.phy.v_angular = st.angular;


        // Mientras me acerco
        return BTNodeStatus::running;
    }
    private:
        AIComponent::DebugInfo debug_ {"Persue", 245, 17, 17, 255};
};