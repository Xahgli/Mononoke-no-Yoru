#include "door.h"
#include <game/utils/colisions/collisionmath.hpp>

void DoorSystem::update(LevelManager &LM)
{
    auto const& pl = LM.getEntityByTag<TPlayer>();
    auto& iv = LM.getComponent<CInventory>(pl);
    auto& pPos = LM.getComponent<CPhysics>(pl).position;

    bool hasSeen{false};

    LM.foreach<SCMPs,STAGs>([&](Entity& e, CDoor& d){
        if(e.hasComponent<CPerception>()){
            auto& cp = LM.getComponent<CPerception>(e);
            auto& doorPos = LM.getComponent<CPhysics>(e).position;
            
            float dx = doorPos.x() - pPos.x();
            float dz = doorPos.z() - pPos.z();
            float distance = std::sqrt(dx * dx + dz * dz);

            if(iv.numKeys > 0 && distance < cp.r){
                auto& m = LM.getSinglentonCMP<CMechanic>();
                    m.canInteract = true;
                    m.seenByLckdDoor = true;
                    hasSeen = true;
                //}

                if(m.moveLckdDoor){
                    auto& p = LM.getComponent<CPhysics>(e);

                    m.moveLckdDoor = false;
                    m.seenByLckdDoor = false;
                    m.canInteract = false;
                    
                    p.position = d.posFin;
                    iv.numKeys--;

                    LM.emit(OpenDoor{e.getID()});

                    if ( p .orientation != 0 ) {
                        auto& cc = LM.getComponent<CCollider>(e);
                        CollMath::recalculateOBB(cc, p.orientation, p.position);
                    }
                    cp.r = 0;
                }
            }else if(distance > cp.r && !hasSeen){
                auto& m = LM.getSinglentonCMP<CMechanic>();
                //if(m.canInteract && m.seenByLckdDoor){
                    m.canInteract = false;
                    m.seenByLckdDoor = false;
                //}
            }
        }
    });
}