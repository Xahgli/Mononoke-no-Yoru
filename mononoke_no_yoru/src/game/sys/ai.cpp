#include "ai.h"
#include <cmath>
#include <algorithm>
#include <iostream>
#include <array>
#include <random>
#include "../utils/stbeh/steeringbehaviours.tpp"
#include "../utils/bt/behaviourtree.hpp"

void
perception(BlackBoardComponent&bb, AIComponent& ai, float const dt) {
    // Acumular delta hasta alcanzar el tiempo de percepcion
    ai.accumulated_dt += dt;
    if (ai.accumulated_dt <= ai.perception_time ) return;
    // Alcanzado
    ai.accumulated_dt -= ai.perception_time;


    // Perception
    if ( bb.tactive) {     
        ai.behaviour = bb.behavior;
        ai.tx = bb.tx;
        ai.ty = bb.ty;
        ai.tz = bb.tz;
        ai.teid    = bb.teid;        
    }
}


void 
AISystem::update(LevelManager& LM, AIManager& AIM,float const dt) const noexcept {
    BlackBoardComponent& bb { LM.getSinglentonCMP<BlackBoardComponent>() };

    LM.foreach<SYSCMPs,SYSTAGs> ( [&] (Entity& e, AIComponent& ai, CPhysics& phy, CPerception& vis, CCooldown& cdown) {
        if ( !ai.tactive ) return;
        // Percibir el entorno
        perception(bb, ai, dt);
        // Actualizar posicion del target
        ai.tdistance = STBEH::calculatePointDistance( {phy.position.x(),phy.position.y(),phy.position.z() }
                                                    , {ai.tx,ai.ty,ai.tz}      );
        // Si tenLMos un arbol de comportamiento, run and exit
        auto& bt = AIM[ai.BTId];
        bt.run( {LM,e,ai,phy,dt,vis,cdown} );
        

    });
        bb.tactive = false;


}