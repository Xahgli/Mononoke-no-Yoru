#include "lifet.h"

void
LifeTimeSystem::update(LevelManager& LM, float deltatime) const noexcept {
    auto& m = LM.getSinglentonCMP<CMechanic>();
    LM.foreach<SCMPS,STAGS>([&LM,deltatime,&m](Entity& e, CLifeTime& cl) {
        cl.lifetime -= deltatime;
        if ( cl.lifetime <= 0.0f){
            LM.addEntity2Delete(e.getID());
            if (e.hasTag<TMechanic>()) {
            m.actionOn = false;
            m.currentAction = ACT_IDLE;
            }
            if (e.hasTag<TBomb>()){
                auto const& phy = LM.getComponent<CPhysics>(e);
                LM.emit(BombExplodeEvent{phy.position, 15.f});
            } 
            
        } 
    });
}