#include "debuff.h"

void DebuffSystem::init(LevelManager& LM) const noexcept {
    LM.suscribirse<ColisionEvent>([&LM](ColisionEvent const& event) {
        
        auto e1 = LM.getEntityById(event.id1);
        auto e2 = LM.getEntityById(event.id2);

        if (!e1 || !e2) return;

        // Determinamos cuál es el que aplica el debuf y cuál el objetivo.
        Entity* debuf = nullptr;
        Entity* target = nullptr;

        if (e1->get().hasComponent<CDamage>() && 
            e2->get().hasComponent<CState>()) { debuf = &e1->get(); target = &e2->get(); }
        else if (e2->get().hasComponent<CDamage>() && 
                e1->get().hasComponent<CState>()) { target = &e1->get(); debuf = &e2->get(); }

        if (!debuf || !target) return;    

        auto const& cdebuf = LM.getComponent<CDamage>(*debuf);
        if (cdebuf.debuf_t == State_t::None) return;

        auto& state = LM.getComponent<CState>(*target);
        switch (cdebuf.debuf_t)
        {
        case State_t::Slow:
            if (state.currentState != State_t::None) return;
               
            state.currentState = State_t::Slow;
            state.duration = cdebuf.debuf_duration;
            state.slowAmount = cdebuf.slow_percent;
            break;
        case State_t::Knock_Up:
            if(!(debuf->hasTag<TBounce>() && (target->hasTag<TBounce>() || target->hasTag<TEnemy>())) && !(!debuf->hasTag<TDoDamage>() && target->hasTag<TPlayer>())){
               state.knockbackDir = (LM.getComponent<CPhysics>(*target).position - LM.getComponent<CPhysics>(*debuf).position ).normalized();
                LM.getComponent<CPhysics>(*target).rooted = false;
                state.duration = cdebuf.debuf_duration;
                state.currentState = State_t::Knock_Up;
                state.debuffApply = false;
                state.accumulated_dt = 0;
                state.knockbackStrength = 20; 
            }
            break;
        case State_t::Root:
            state.currentState = State_t::Root;
            state.duration = cdebuf.debuf_duration;
            state.debuffApply = false;
            state.accumulated_dt = 0;
            break;
        default:
            break;
        }
    });
}

void DebuffSystem::update(LevelManager& LM, float delta) const noexcept {

    LM.foreach<SCMPS,STAGS>([delta](Entity&, CPhysics& p, CState& s) {
        if ( s.currentState != State_t::None) {
            s.accumulated_dt += delta;
            switch (s.currentState)
            {
            case State_t::Slow:{
                if ( !s.debuffApply ) {
                    // Aplicar slow
                    p.slowPer = s.slowAmount;
                    s.debuffApply = true;
                }
                break;
            }
            case State_t::Knock_Up: {
                if (!s.debuffApply) {
                    s.debuffApply = true;
                    p.velocitys = s.knockbackDir * s.knockbackStrength;
                }
                break;
            }

            case State_t::Root: {
                if (!s.debuffApply) {
                    s.debuffApply = true;
                    p.rooted = true;
                    p.velocitys = { 0.f, 0.f, 0.f };
                    p.v_linear = 0.f;
                    p.v_angular = 0.f;
                }
                break;
            }
            
            default:
                break;
            }
            if ( s.accumulated_dt >= s.duration) {
                // Limpiar el debuff
                p.slowPer = 1.f;

                s.currentState = State_t::None;
                s.debuffApply = false;
                s.accumulated_dt = 0;
                p.rooted = false;
            }
        }
        
    });
}