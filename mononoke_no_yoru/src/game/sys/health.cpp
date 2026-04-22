#include "health.h"


void HealthSystem::init(LevelManager& LM) const noexcept {

    LM.suscribirse<ColisionEvent>([&LM](ColisionEvent const& event) {
        auto e1 = LM.getEntityById(event.id1);
        auto e2 = LM.getEntityById(event.id2);
        if (!e1 || !e2) return;

        // Determinamos cuál es el atacante y cuál el objetivo.
        Entity* damager = nullptr;
        Entity* other = nullptr;

        if (e1->get().hasTag<TDoDamage>() && e2->get().hasComponent<CHealth>()) { damager = &e1->get(); other = &e2->get(); }
        else if (e2->get().hasTag<TDoDamage>() && e1->get().hasComponent<CHealth>()) { damager = &e2->get(); other = &e1->get(); }

        if(e1->get().hasTag<TBounce>() && !e1->get().hasTag<TDoDamage>() && e1->get().hasComponent<CCooldown>()){
            if(LM.getComponent<CCooldown>(*e1)[CooldownType::Bscattack].isReady())  {e1->get().addTag<TDoDamage>();}
        }
        if(e2->get().hasTag<TBounce>() && !e2->get().hasTag<TDoDamage>() && e2->get().hasComponent<CCooldown>()){
            if(LM.getComponent<CCooldown>(*e2)[CooldownType::Bscattack].isReady())  {e2->get().addTag<TDoDamage>();}
        }

        if (!damager || !other) return;
        if (damager->hasTag<TMechanic>() && other->hasTag<TPlayer>()) return;
        if (damager->hasTag<TBounce>() && other->hasTag<TEnemy>()) return;
        // Verificamos que el objetivo tenga vida antes de aplicar daño
        auto& healthOther = LM.getComponent<CHealth>(*other);
        auto& healthDamager = LM.getComponent<CDamage>(*damager);
        healthOther.damage += healthDamager.damage;  // Aplica el daño
        if (other->hasTag<TEnemy>() && other->hasComponent<CPerception>()) {
            auto& perception = LM.getComponent<CPerception>(*other);
            perception.seen = true;; // Actualiza el objetivo del enemigo

        } // Emitimos el evento de daño al jugador
        if ( damager->hasTag<TDestroyOnImpact>() ) LM.eraseTag<TDoDamage>(*damager); // Si el atacante tiene el tag de destruir, no aplica daño al objetivo
        
        if(damager->hasTag<TBounce>()){
            auto& cd = LM.getComponent<CCooldown>(*damager);
                if(damager->hasTag<TDoDamage>() && other->hasTag<TPlayer>()){
                    damager->eraseTag<TDoDamage>();
                    cd[CooldownType::Bscattack].reset();
                }
                
            }
            
    });
}

void HealthSystem::update(LevelManager& LM) const noexcept {
    LM.foreach<SCMPs,STAGs>([&] (Entity& e, CHealth& h) {

        if( h.healing != 0) {
            h.health += h.healing;
            h.healing = 0;
        }

        if (h.damage != 0) {
            h.health -= (h.damage * h.damageReduction);
            h.damage = 0;


        }
        
        h.health = std::clamp(h.health, 0, h.hMax);
        if (h.health == 0) {
            if (e.hasTag<TPlayer>()) LM.emit(PlayerDeath{});
            else{
                LM.addEntity2Delete(e.getID());
            }    
        }

    });
}