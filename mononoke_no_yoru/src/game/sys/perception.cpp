#include "perception.h"
#include <iostream>


bool isInVisionRadius(const vec3D<float>& enemyPos, float visionRadius, const vec3D<float>& playerPos) {
    float distanceSquared = (enemyPos - playerPos).lengthSQ(); // Evita calcular la raíz cuadrada innecesariamente
    return distanceSquared <= (visionRadius * visionRadius); // Compara con el radio al cuadrado
}


bool isInVisionCone(const vec3D<float>& enemyPos, float orientation, const CPerception& vision, const vec3D<float>& playerPos) {
    // 1. Optimización temprana: si no está en el radio de visión, descartamos.
    if (!isInVisionRadius(enemyPos, vision.visionDistance, playerPos)) return false;

    // 2. Vector dirección del enemigo (hacia donde mira en el plano XZ)
    vec3D<float> dirEnemy = { std::cos(orientation), 0.f, std::sin(orientation) };  // Dirección del enemigo en el plano XZ

    // 3. Vector dirección del enemigo hacia el jugador
    vec3D<float> dirToPlayer = (playerPos - enemyPos).normalized(); // Dirección desde el enemigo hasta el jugador

    // 4. Producto punto para calcular el ángulo entre los vectores
    float dotProduct = dirEnemy.dotProduct(dirToPlayer); // Producto punto entre la dirección del enemigo y la dirección hacia el jugador

    // 5. Comparar con el ángulo del cono (convertimos fov en un coseno para evitar arcoseno)
    float cosHalfFov = std::cos(vision.fov * std::numbers::pi / 360.0f); // Convertir FOV a coseno

    // 6. Determinar si está dentro del cono
    return dotProduct >= cosHalfFov;
}



void PerceptionSystem::update(LevelManager& LM) const noexcept{
    //para conseguir la pos del jugador
    auto const& eP      = LM.getEntityByTag<TPlayer>();
    auto const& pPlayer = LM.getComponent<CPhysics>(eP);
    //auto const& cs      = LM.getComponent<CSound>(eP);
    //auto&       bb      = LM.getSinglentonCMP<BlackBoardComponent>();
    LM.foreach<SCMPs,STAGs>([&] (Entity& e, CPhysics& p, CPerception& v, AIComponent& ai) {
    //---------------------------------------------------------------------------------------------------------
    // SISTEMA VISUAL
    //---------------------------------------------------------------------------------------------------------
        v.seen = false;
        
        if(v.type == VISION_RADIUS){
            v.seen = isInVisionRadius(p.position,v.r, pPlayer.position);
        }
        else if ( v.type == VISION_CONE) v.seen = isInVisionCone(p.position,p.orientation,v,pPlayer.position);

        if (v.seen) {
            if (!v.boosted) {  // Si aún no ha sido aumentado
                v.type = VISION_RADIUS;
                v.boosted = true;
            }

        } 
        else {
            if (v.boosted) {  // Si ya no ve al jugador y antes había sido aumentado
                if(!e.hasComponent<CSwitch>() && !e.hasComponent<CDoor>() && !e.hasComponent<CInventory>() && !e.hasComponent<CDialogue>()){
                    v.type = VISION_CONE;
                }

                v.boosted = false;
            }
        }

        if(v.seen != v.prevSeen && e.hasTag<TEnemy>()){
            LM.emit(EnemyStateSound{e.getID(), v.seen});
        }

        v.prevSeen = v.seen;


    //---------------------------------------------------------------------------------------------------------
    // SISTEMA AUDITIVO
    //---------------------------------------------------------------------------------------------------------
        v.hearing = false;
        // condiciones para or
        
        bool jumping = pPlayer.isJumping;
        bool walking = pPlayer.v_linear != 0;
        
        if ( ai.tdistance > v.hearing_range ) return; 
        
        if ( jumping || walking ) {
                v.hearing = true;
                v.lastHearPos = pPlayer.position;
        }    
        
        
            
        
    });
}