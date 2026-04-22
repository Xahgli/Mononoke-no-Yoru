#include "aiBasic.h"
#include "../utils/_aux/phy.tpp"
#include <cmath>

void AIBasicSystem::update(LevelManager& , Fabrica& ) const noexcept{
/*
//para conseguir la pos del jugador
auto const& e = LM.getEntityByTag<TPlayer>();
auto const& pPlayer = LM.getComponent<CPhysics>(e);

LM.foreach<SCMPs,STAGs>([&] (Entity& e, CPhysics& p, CPerception& v, CCooldown& cc, CState& s) {
    p.v_linear = 0.f;
    
    if(v.seen){
            // Calcular la orientacion
            p.orientation = PHY::getOrientation(p.position,pPlayer.position);
            if (e.hasTag<TOktorok>()) {
                if(cc[CooldownType::Shoot].isReady()) {
                    cc[CooldownType::Shoot].reset();
                    auto const& col = LM.getComponent<CCollider>(e);
                    LM.emit(FireBulletEvent{});
                    fa.createBullet(PHY::calcPos(p,col)
                    , p.orientation
                    ,50.f);
                    
                }
            }else{
                // A ver a cuento estamos del jugador
                
                //float distance = PHY::distance3D(pPlayer.position, p.position);
                if ( s.currentState != State_t::Knock_Up) p.v_linear = p.KMaxVLin;
                if ( cc[CooldownType::Bscattack].isReady() ) {
                    // puedo hacer daño
                    e.addTag<TDoDamage>();
                    
                }
            } 
            
        }
        
    });
    */
}