#pragma once
#include <game/utils/bt/node.hpp>
#include <game/utils/stbeh/steeringbehaviours.hpp>
#include <game/utils/colisions/collisionmath.hpp>

struct BTActionBite : BTNode {

    Point3D_t calcPos(const CPhysics& p,float dist) const noexcept{
        // Calcular la direccioon del movimiento 
        vec3D<float> direccion {std::cos(p.orientation), 0, std::sin(p.orientation)};
        // Calcular la nueva posicion 20 bloques adelante
        Point3D_t pos = p.position + ( direccion * dist);
        return pos;
    }

    BTNodeStatus run(EntityContext_t& ectx) noexcept final {
        ectx.ai.debug = debug_;
        if (bite) {
            wait += ectx.dt;
            if (wait >= wait_time) {
                bite = false;
                wait = 0;
                return BTNodeStatus::success;
            }
            return BTNodeStatus::running;
        }

        bool cc_ready = ectx.LM.getComponent<CCooldown>(ectx.entity)[CooldownType::Bscattack].isReady();
        if ( !cc_ready ) return BTNodeStatus::fail;

        float lenght = ectx.LM.getComponent<CCollider>(ectx.entity).size.x();
        auto pos = calcPos(ectx.phy,lenght/2 + 5);
        ectx.LM.emit(BiteEvent{pos, CollMath::calculateOBB(pos,10,2,10,ectx.phy.orientation), 10, 2, 10, ectx.phy.orientation});
        bite = true;
        // Actualizar cooldown
        ectx.LM.getComponent<CCooldown>(ectx.entity)[CooldownType::Bscattack].reset();
        return BTNodeStatus::running;
    }

    private:
        AIComponent::DebugInfo debug_ {"Bite", 209, 30, 2, 255};
        float wait {0};
        float wait_time {1};
        bool bite {false};
};