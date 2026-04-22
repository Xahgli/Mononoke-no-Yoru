#pragma once
#include <game/utils/bt/node.hpp>
#include <game/utils/_aux/phy.hpp>


struct BTActionSpyderweb : BTNode {
    Point3D_t targetPos(CPhysics const& target_phy,CPhysics const& phy, float bullet_speed) {
        vec3D<float> velocidad{};
        velocidad.x() = (target_phy.v_linear * target_phy.slowPer) * std::cos(target_phy.orientation);
        velocidad.z() = (target_phy.v_linear * target_phy.slowPer) * std::sin(target_phy.orientation);
        
        // Calculate the time it takes for the bullet to reach the target
        float distance_to_target = std::sqrt(std::pow(target_phy.position.x() - phy.position.x(), 2) +
                                             std::pow(target_phy.position.z() - phy.position.z(), 2));
        float time_to_target = distance_to_target / bullet_speed;
        
        // Predict future position based on the time it takes for the bullet to reach the target
        vec3D<float> futurePos = target_phy.position + (time_to_target * velocidad);
        return Point3D_t{futurePos.x(), futurePos.y(), futurePos.z()};
    }
    

    void fireBullet(LevelManager& LM,vec3D<float> pos, Point3D_t target, float Vmax){
        float dir = std::atan2(target.z - pos.z(), target.x - pos.x());

        LM.emit(FireSpyderwebEvent{pos,dir,Vmax,dmg});

    }

    BTNodeStatus run(EntityContext_t& ectx) noexcept final {
        if ( !ectx.cdown[CooldownType::Shoot].isReady() ) return BTNodeStatus::fail;
        ectx.ai.debug = debug_;
        // Calcular la futura poscion del jugador
        // y disparar
        auto& player = ectx.LM.getEntityByTag<TPlayer>();
        auto const& p = ectx.LM.getComponent<CPhysics>(player);
        Point3D_t target = targetPos(p,ectx.phy,90);
        // Disparar
        auto& cc = ectx.LM.getComponent<CCollider>(ectx.entity);
        fireBullet(ectx.LM,PHY::calcPos(ectx.phy,cc),target,90);
        ectx.cdown[CooldownType::Shoot].reset();
        ectx.phy.v_linear = 0;
        ectx.phy.v_angular = 0;
        ectx.phy.a_linear = 0;
        ectx.phy.a_angular = 0;
        return BTNodeStatus::success;
    }
private:
    int dmg {10};
    AIComponent::DebugInfo debug_ {"Shoot", 209, 23, 88, 255};

};