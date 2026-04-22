#include "bullet.h"
#include <cmath>
#include <iostream>

void BulletSystem::init(LevelManager& LM) const noexcept {

    LM.suscribirse<ColisionEvent>([&LM](ColisionEvent const& event) {
        auto e1 { LM.getEntityById(event.id1) };
        auto e2 { LM.getEntityById(event.id2) };

        if ( !e1 || !e2 ) return;
        if (e1->get().hasTag<TBullet>() 
            && !e2->get().hasTag<TAnimation>()) {

                 LM.addEntity2Delete(e1->get().getID()); }
        if (e2->get().hasTag<TBullet>() 
                && !e1->get().hasTag<TAnimation>()) { 

                    LM.addEntity2Delete(e2->get().getID());}

    });
}

void BulletSystem::update(LevelManager& LM) const noexcept {

    LM.foreach<BSCMPs,BSTAGs>([&] (Entity&,CPhysics& p) {
        p.v_linear = p.KMaxVLin;
    });
}
