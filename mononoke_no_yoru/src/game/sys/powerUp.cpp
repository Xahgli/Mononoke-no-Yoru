#include "powerUp.h"
#include <random>

void PowerUpSystem::init(LevelManager& LM) noexcept{ 
    LM.suscribirse<ColisionEvent>([&LM] (ColisionEvent event){
        auto e1 = LM.getEntityById(event.id1);
        auto e2 = LM.getEntityById(event.id2);
        if(!e1 || !e2) return;

        Entity* pu = nullptr;
        Entity* other = nullptr;

        if(e1->get().hasTag<TBox>() && (e2->get().hasTag<TBullet>() || e2->get().hasTag<TBatack>() || e2->get().hasTag<TPowerAtt>() || e2->get().hasTag<TExplosion>())){
            pu = &e1->get();
            other = &e2->get();
        }
        else if(e2->get().hasTag<TBox>() && (e1->get().hasTag<TBullet>() || e1->get().hasTag<TBatack>() || e1->get().hasTag<TPowerAtt>() || e1->get().hasTag<TExplosion>())){
            pu= &e2->get();
            other = &e1->get();
        }
        else if((e1->get().hasTag<THealthPack>() || e1->get().hasTag<TManaPack>() || e1->get().hasTag<TCoin>()) && e2->get().hasTag<TPlayer>()){
            pu = &e1->get();
            other = &e2->get();
        }
        else if((e2->get().hasTag<THealthPack>() || e2->get().hasTag<TManaPack>() || e2->get().hasTag<TCoin>()) && e1->get().hasTag<TPlayer>()){
            pu = &e2->get();
            other = &e1->get();
        }

        if(!pu || !other) return;

        auto& cp = LM.getComponent<CPowerUp>(*pu);
        cp.hit = true;
    });
}

void PowerUpSystem::spawnPowerUp(LevelManager& , Fabrica& fa, vec3D<float> const pos) noexcept{
    //Iniciar semilla para numeros random
    std::srand(std::time(nullptr));

    int randId = std::rand() % 4;

    if(randId == 0){
         fa.createHealthPack(pos);
    }
    else if(randId == 1){
        fa.createManaPack(pos);
    }
    else if(randId == 2){
        fa.createCoin(pos);
    }
}

void PowerUpSystem::update(LevelManager& LM, Fabrica& fa) noexcept{
    LM.foreach<SCMPs, STAGs>([&](Entity& e, CPowerUp& pu){
        if(pu.hit){
            std::size_t type = 0;
            if(e.hasTag<TBox>()){
                auto phy = LM.getComponent<CPhysics>(e);
                auto pos = phy.position;
                spawnPowerUp(LM, fa, pos);
            }
            else if(e.hasTag<THealthPack>()){
                auto& pl = LM.getEntityByTag<TPlayer>();
                auto& h = LM.getComponent<CHealth>(pl);
                auto& hp = LM.getComponent<CPowerUp>(e);
                h.health += hp.healthValue;
                type = 1;
            }
            else if(e.hasTag<TManaPack>()){
                auto& pl =  LM.getEntityByTag<TPlayer>();
                auto& m = LM.getComponent<CMana>(pl);
                auto& mp = LM.getComponent<CPowerUp>(e);
                m.currentMana += mp.manaValue;
                type = 2;
            }
            else if(e.hasTag<TCoin>()){
                auto& pl =  LM.getEntityByTag<TPlayer>();
                auto& c = LM.getComponent<CInventory>(pl);
                auto& cp = LM.getComponent<CPowerUp>(e);
                c.numCoins += cp.coinValue;
                type = 3;
            }
            LM.addEntity2Delete(e.getID());
            LM.emit(PowerUpEvent{type});
        }
    });
}