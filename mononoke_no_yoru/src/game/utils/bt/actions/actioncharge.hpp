#pragma once
#include <game/utils/bt/node.hpp>
#include <game/utils/stbeh/steeringbehaviours.hpp>

struct BTActionCharge : BTNode {
    BTActionCharge(LevelManager* LM) : LM(LM) { }

    void boost(EntityContext_t& ectx) noexcept {
        // Preparamos para la carga
        auto& e  = ectx.entity;
        ectx.phy.KMaxVLin = charge_speed;
        ectx.phy.kMaxAlin = charge_speed/0.5f;
        ectx.LM.addComponent<CDamage>(e,CDamage{
            .damage = 30,
            .debuf_t = State_t::Knock_Up,
            .debuf_duration = 1.5f
        });
        ectx.LM.addTag<TDoDamage>(e);
        auto id_ = ectx.entity.getID();
        listenerID = ectx.LM.suscribirse<ColisionEvent>([id_, this](ColisionEvent const& event) {
        
            if (colision) {
                return;
            }
        
            auto e1 = LM->getEntityById(event.id1);
            auto e2 = LM->getEntityById(event.id2);
        
            if (!e1 || !e2) {
                return;
            }
        
        
            if (event.id1 != id_ && event.id2 != id_) {
                return;
            }
        
            Entity* other = nullptr;
            Entity* self = nullptr;
            if (event.id1 == id_) {
                other = &e2->get();
                self = &e1->get();
            } else {
                other = &e1->get();
                self = &e2->get();
            }
        
        
            if (other->hasTag<TPlayer>() || other->hasTag<TWall>() || other->hasTag<TShield>()) {
                auto& phy = LM->getComponent<CPhysics>(*self);
                phy.KMaxVLin = 25.f;
                phy.kMaxAlin = 25.f/0.5f;
                LM->eraseComponent<CDamage>(*self);
                LM->eraseTag<TDoDamage>(*self);
                phy.v_linear = 0;
                phy.a_linear = 0;
                colision = true;
                LM->unsuscribe<ColisionEvent>(listenerID);
            } else {
            }
        });
        
        boosted = true;
    }

    BTNodeStatus run(EntityContext_t& ectx) noexcept final {
        ectx.ai.debug = debug_;
        if ( colision ) {
            time += ectx.dt;
            if ( time >= wait_time ) {
                boosted = false;
                colision = false;
                time = 0.f;
                return BTNodeStatus::success;
            }else {
                return BTNodeStatus::running;
            }
        }

        auto target = ectx.LM.getEntityById(ectx.ai.teid);

        if ( !target ) return BTNodeStatus::fail;
        
        if ( !boosted )  boost(ectx);
        
        // Hacemos la carga
        auto steer = STBEH::persue(ectx.phy,ectx.LM.getComponent<CPhysics>(*target),0.1f);
        
        ectx.phy.a_linear = steer.lineal;
        ectx.phy.v_angular = steer.angular;

        // Mientras cargo
        return BTNodeStatus::running;
    }

    private:
        AIComponent::DebugInfo debug_ {"Charge", 209, 30, 2, 255};
        LevelManager* LM;
        EventManager::ListenerID listenerID;
        bool boosted {false};
        bool colision {false};
        float charge_speed {40.f};
        float wait_time {2.5f};
        float time {0.0f};
};