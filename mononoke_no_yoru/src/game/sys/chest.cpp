#include "chest.h"

#include <iostream>

void ChestSystem::update(LevelManager &LM)
{
    auto const& pl = LM.getEntityByTag<TPlayer>();
    auto& piv = LM.getComponent<CInventory>(pl);

    bool hasSeen{false};

    LM.foreach<SCMPs,STAGs>([&](Entity& e, CInventory& iv){
        if(!e.hasTag<TPlayer>()){
            auto& cp = LM.getComponent<CPerception>(e);

            if(cp.seen){
                auto& m = LM.getSinglentonCMP<CMechanic>();
                m.canInteract = true;
                m.seenByChest = true;
                hasSeen = true;

                if(m.getItemChest){
                    LM.emit(OpenChest{e.getID()});
                    auto& r = LM.getComponent<CRender>(e);

                    r.r = 151;
                    r.g = 151;
                    r.b = 151;
                    
                    m.seenByChest = false;
                    m.canInteract = false;
                    m.getItemChest = false;

                    if(iv.hasGun){
                        piv.hasGun = true;
                    }else if(iv.numKeys > 0){
                        piv.numKeys++;
                    }

                    cp.r = 0;
                }
            }else if(!cp.seen && !hasSeen){
                auto& m = LM.getSinglentonCMP<CMechanic>();
                if(m.canInteract && m.seenByChest){
                    m.canInteract = false;
                    m.seenByChest = false;
                }
            }
        }
    });
}