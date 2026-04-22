#include "mana.h"

void ManaSystem::update(LevelManager& LM,float delta) const noexcept {
    LM.foreach<SCMPS,STAGS>([delta](Entity&, CMana& mana) {
        if( mana.regenFactor > 0) {
            mana.accumulated_dt += delta;
            if (mana.accumulated_dt >= 1.f) {
                // recuperamos el mana
                mana.regenInterval += delta;
                if ( mana.regenInterval >= 0.1f) {

                    mana.regenInterval = 0;
                    mana.currentMana += 2;
                    mana.regenFactor -= 2;
                    if ( mana.regenFactor <= 0) {
                        mana.accumulated_dt = 0;
                        mana.regenFactor = 0;
                    }
                }
            }
        }
        if(mana.currentMana>mana.maxMana){
            mana.currentMana = mana.maxMana;
        }
    });
}