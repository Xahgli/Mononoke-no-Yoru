#include "puzzle.h"
#include <iostream>

void PuzzleSystem::init(LevelManager& LM) noexcept {
    LM.suscribirse<ColisionEvent>([&LM](ColisionEvent event){
        auto e1 = LM.getEntityById(event.id1);
        auto e2 = LM.getEntityById(event.id2);
        if(!e1 || !e2){
            
            return;  
        } 

        Entity* sw = nullptr;
        Entity* other = nullptr;

        
        if(e1->get().hasTag<TSwitchH>() && (e2->get().hasTag<TBullet>() || e2->get().hasTag<TBatack>() || e2->get().hasTag<TPowerAtt>() || e2->get().hasTag<TExplosion>())){
            sw = &e1->get();
            other = &e2->get();
        }
        else if(e2->get().hasTag<TSwitchH>() && (e1->get().hasTag<TBullet>() || e1->get().hasTag<TBatack>() || e1->get().hasTag<TPowerAtt>() || e1->get().hasTag<TExplosion>())){
            sw = &e2->get();
            other = &e1->get();
        }
        else if((e1->get().hasComponent<CSwitch>() && e1->get().hasComponent<CDoor>()) && (e2->get().hasTag<TPlayer>() || e2->get().hasTag<TDraggable>())){
            sw = &e1->get();
            other = &e2->get();
        }
        else if((e2->get().hasComponent<CSwitch>() && e2->get().hasComponent<CDoor>()) && (e1->get().hasTag<TPlayer>() || e1->get().hasTag<TDraggable>())){
            sw = &e2->get();
            other = &e1->get();
        }

        if(!sw || !other){
            LM.foreach<SCMPs,STAGs>([&](Entity& e, CSwitch& s, CRender& ){
                if(!e.hasTag<TPlayer>()){
                    s.isBeingPressed = false;
                }
            });
            return;
        }

        if (event.id2 < event.id1) return;

        auto& s = LM.getComponent<CSwitch>(*sw);
        s.isBeingPressed = true;
        if(s.activeTime > 0.f){
            s.timeLeft = s.activeTime;
        }

        LM.emit(DoorSwitch{});

    });
}

void PuzzleSystem::update(LevelManager& LM, float delta) noexcept {

    LM.foreach<SCMPs,STAGs>([&](Entity& e, CSwitch& s, CRender& r){
        if(!e.hasTag<TPlayer>()){
            bool wasActive = s.isActive;
            if(s.activeTime <= 0.f){
                if(s.isBeingPressed) {
                    s.isActive = true;
                }

                if(s.isActive){
                    r.r = s.colOn.x();
                    r.g = s.colOn.y();
                    r.b = s.colOn.z();
                }
            }
            else{
                if(s.isBeingPressed) {
                    s.isActive = true;
                }
                else{
                    s.isActive = false;
                }

                if(s.isActive || s.timeLeft > 0.f){
                    s.timeLeft -= delta;
                    r.r = s.colOn.x();
                    r.g = s.colOn.y();
                    r.b = s.colOn.z();
                }
                else if(s.timeLeft <= 0.f){
                    if(!s.isBeingPressed){
                        s.isActive = false;
                        r.r = s.colOff.x();
                        r.g = s.colOff.y();
                        r.b = s.colOff.z();
                    }
                }
                else{
                    r.r = s.colOff.x();
                    r.g = s.colOff.y();
                    r.b = s.colOff.z();
                }
            }

            if (!wasActive && s.isActive) {
                LM.emit(DoorOpen{e.getID()});
            }

            auto& puerta = LM.getEntityById(s.doorId)->get();
            auto& d = LM.getComponent<CDoor>(puerta);
            auto& p = LM.getComponent<CPhysics>(puerta);
            
            if(s.isActive || s.timeLeft>0.f){
                LM.emit(DoorTime{e.getID(), s.timeLeft});
                p.position = d.posFin; 
            }
            else{
                p.position = d.posIni;
            }

            if(e.hasTag<TSwitchInt>()){
                auto& v = LM.getComponent<CPerception>(e);
                auto& pl = LM.getEntityByTag<TPlayer>();
                auto& m = LM.getSinglentonCMP<CMechanic>();
                auto sp = LM.getComponent<CSwitch>(pl);

                if(v.seen){
                    m.canInteract = true;
                    m.seenBySwitch = true;
                    if(sp.activateSwitch){
                        if(!s.isActive){
                            s.isActive = true;
                            if(s.activeTime > 0.f){
                                s.timeLeft = s.activeTime;
                            }
                        }
                        sp.activateSwitch = false;
                    }
                }
                else{
                    m.canInteract = false;
                    m.seenBySwitch = false;
                }
            }
            if(e.hasComponent<CDoor>()){
                auto& dp = LM.getComponent<CDoor>(e);
                auto& pp = LM.getComponent<CPhysics>(e);
                if(s.isActive){
                    pp.position = dp.posFin;
                }
                else{
                    pp.position = dp.posIni;
                }
            }
        }

    });

    LM.foreach<MP::TypeList<CSwitch>,STAGs>([&](Entity& e, CSwitch& s){
        if(!e.hasTag<TPlayer>()){
            s.isBeingPressed = false;
        }
    });
}