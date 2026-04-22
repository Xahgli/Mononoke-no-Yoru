#include "cooldown.h"

void CooldownSystem::update(LevelManager& LM, float delta){

    LM.foreach<SCMPS,STAGS>([delta](Entity&, CCooldown& cc) {

        for (auto& cooldown : cc.cooldowns) {
            if(cooldown.timeRemaining > 0.0f) {
                cooldown.timeRemaining -= delta;
                if( cooldown.timeRemaining < 0.0f) {
                    cooldown.timeRemaining = 0;
                }
            }
        }

    });
}