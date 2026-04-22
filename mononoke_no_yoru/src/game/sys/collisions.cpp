#include "collisions.h"

#include <game/utils/colisions/collisionmath.tpp>

float getMinDistance(CCollider const& cc1, CCollider const& cc2) {
    float d1 = std::max(cc1.size.x(), std::max(cc1.size.y(),cc1.size.z())) + 2* cc1.radius + cc1.height;

    float d2 = std::max(cc2.size.x(), std::max(cc2.size.y(),cc2.size.z())) + 2* cc2.radius + cc2.height;
    return d1 + d2;
}

void CollisionSystem::HandleEntityCollision(CCollider& cc1, CPhysics& p1, CCollider& cc2, CPhysics& p2) const noexcept {

    const float epsilon = 0.0001f;
    const int maxIterations = 10;
    

    std::optional<vec3D<float>> mtv;
    int iterationCount = 0;
    
    while (CollMath::detectCollision(cc1, cc2) && iterationCount < maxIterations) {
        mtv = CollMath::computeMTV(cc1, cc2);
        if (!mtv.has_value() || mtv.value().lengthSQ() < epsilon) {
            break;
        }

        vec3D<float> correction = mtv.value();

        // Chequear si la corrección aleja más respecto a la posición previa
        vec3D<float> proposedPosition1 = p1.position - correction;
        float distanceP1 = (proposedPosition1 - p1.prevpos).length();
        float currentDistanceP1 = (p1.position - p1.prevpos).length();
        bool condition1 = distanceP1 > currentDistanceP1;

        if (condition1) {
            correction = -correction;
        }

        // --- NUEVO BLOQUE: solo mueve la cápsula si la colisión es vertical y la otra es AABB ---
        if (cc1.type == CCollider::Type::CAPSULE && cc2.type == CCollider::Type::AABB) {
        // Si el MTV es principalmente vertical (mayor componente Y)
        if (std::abs(correction.y()) > std::abs(correction.x()) && std::abs(correction.y()) > std::abs(correction.z())) {
            // Solo si la cápsula está cayendo (velocidad Y negativa)
            if (p1.velocitys.y() < 0) {
                p1.isGrounded = true;
                p1.velocitys.y() = 0;
            }
            p1.position -= correction;
            cc1.worldPosition = p1.position + cc1.offset;
            // No muevas la caja
            cc2.worldPosition = p2.position + cc2.offset;
            iterationCount++;
            continue;
        }
    }
        // --- FIN NUEVO BLOQUE ---

        // Aplicar la corrección a las posiciones de los colliders considerando la masa
        float totalMass = p1.mass + p2.mass;
        float massRatio1 = (p2.mass / totalMass);
        float massRatio2 = (p1.mass / totalMass);

        if (p1.mass > 0) {
            p1.position -= correction * massRatio1;
        }
        if (p2.mass > 0) {
            p2.position += correction * massRatio2;
        }

        cc1.worldPosition = p1.position + cc1.offset;
        cc2.worldPosition = p2.position + cc2.offset;

        iterationCount++;
    }
        

}

void CollisionSystem::HandlePlataformColl(CCollider& cc1, CPhysics& p1, CCollider& cc2) const noexcept {
    // Calcular las posiciones base y tope de la cápsula y el AABB
    auto cc1_pair = CollMath::getBaseAndTop(cc1);
    float base_cc1 = cc1_pair.first;
    float top_cc1 = cc1_pair.second;

    auto cc2_pair = CollMath::getBaseAndTop(cc2);
    float base_cc2 = cc2_pair.first;
    float top_cc2 = cc2_pair.second;

    float dist = top_cc2 - base_cc1;

    CCollider preC = cc1;
    const float epsilon = 0.0001f; // Margen de error
    preC.worldPosition.y() = p1.prevpos.y() + preC.offset.y() ;
    if (CollMath::detectCollision(preC, cc2)) {
        if ( dist < 1.f){
                p1.isGrounded = true;
                p1.velocitys.y() = 0;
                p1.position.y() = p1.prevpos.y();
                cc1.worldPosition.y() = p1.position.y();      
        }else {

        p1.position.x() = p1.prevpos.x();
        p1.position.z() = p1.prevpos.z();
        cc1.worldPosition.x() = p1.prevpos.x() + cc1.offset.x();
        cc1.worldPosition.z() = p1.prevpos.z() + cc1.offset.z();      
        }
    }else {
        // Detectar colisión en el eje Y
        if (base_cc1 <= top_cc2 && top_cc1 >= base_cc2) {

            // Caso 1: Colisión desde arriba (caída)
            if (p1.velocitys.y() < 0) {
                p1.isGrounded = true;
                p1.velocitys.y() = 0;
                p1.position.y() = top_cc2 + (cc1.worldPosition.y() - base_cc1 - cc1.offset.y()) + epsilon;
                cc1.worldPosition.y() = p1.position.y() + cc1.offset.y();
            }
            // Caso 2: Colisión desde abajo (salto)
            else if (p1.velocitys.y() > 0 && top_cc1 >= base_cc2) {
                p1.velocitys.y() = 0;
                p1.position.y() = base_cc2 - (cc1.worldPosition.y() - base_cc1 + cc1.offset.y()) - epsilon;
                cc1.worldPosition.y() = p1.position.y() + cc1.offset.y();
            }

        }
    }
}

CollisionSystem::CollisionType CollisionSystem::analyzeCollision(Entity& e1, CCollider const& cc1, Entity& e2, CCollider const& cc2) const {
    if ( ( e1.hasTag<TBullet>() || e2.hasTag<TBullet>()) && (e2.hasTag<TCamCollider>() || e1.hasTag<TCamCollider>())) return CollisionType::Abort;
    if ( ( e1.hasTag<TBullet>() || e2.hasTag<TBullet>()) && (cc1.isTrigger || cc2.isTrigger)) return CollisionType::Abort;
    if ( ( e2.hasTag<TEnemy>() || e1.hasTag<TEnemy>()) && (e2.hasTag<TCamCollider>() || e1.hasTag<TCamCollider>())) return CollisionType::Abort;
    
    if (cc1.isTrigger || cc2.isTrigger ) return CollisionType::Trigger;
    
    if ( (e2.hasTag<TSpyder>() || e1.hasTag<TSpyder>() ) && ( e2.hasTag<TSpyderweb>() || e1.hasTag<TSpyderweb>())) return CollisionType::Abort;

    if ( ( e1.hasTag<TBullet>() || e2.hasTag<TBullet>()) ) return CollisionType::Bullet;

    if ( (e2.hasTag<TPush>() || e1.hasTag<TPush>() ) && ( e2.hasTag<TDraggable>() || e1.hasTag<TDraggable>())) return CollisionType::Push;

    if ( (e2.hasTag<TDestroyable>() || e1.hasTag<TDestroyable>() ) && ( e2.hasTag<TExplosion>() || e1.hasTag<TExplosion>())) return CollisionType::Destroy;

    if ( (e2.hasTag<TGravityAffected>() || e1.hasTag<TGravityAffected>() ) && ( e2.hasTag<TFloor>() || e1.hasTag<TFloor>())) return CollisionType::Ground;

    if ( (e2.hasTag<TGravityAffected>() && e1.hasTag<TGravityAffected>() ) ) return CollisionType::Dead;
    
    if ( ( e1.hasTag<TExplosion>() || e2.hasTag<TExplosion>()) ) return CollisionType::Nothing;

    if ( ( e1.hasTag<TBounce>() && (!e2.hasTag<TWall>() && !e2.hasTag<TFloor>())) || ( e2.hasTag<TBounce>() && (!e1.hasTag<TWall>() && !e1.hasTag<TFloor>())) ) return CollisionType::Nothing;
    

    if ( ( e1.hasTag<TMechanic>() && e1.hasTag<TDoDamage>() && e2.hasTag<TEnemy>() ) 
        || ( e2.hasTag<TMechanic>() && e2.hasTag<TDoDamage>() && e1.hasTag<TEnemy>()) ) return CollisionType::Damage2Enemy;
    

    if ( ((e1.hasTag<TBounce>() && ((e2.hasTag<TWall>()) || e2.hasTag<TDoor>()) ) || (e2.hasTag<TBounce>() && ((e1.hasTag<TWall>()) || e1.hasTag<TDoor>()) )) || ((e2.hasTag<TWall>() || e1.hasTag<TWall>() ) && ( e2.hasTag<TDraggable>() || e1.hasTag<TDraggable>()))) return CollisionType::Bounce;

    if ( (e2.hasTag<TMechanic>() || e1.hasTag<TMechanic>() ) && ( e2.hasTag<TDraggable>() || e1.hasTag<TDraggable>())) return CollisionType::Nothing;

    if ( (e2.hasTag<TBounce>() || e1.hasTag<TBounce>() ) && ( e2.hasTag<TPlayer>() || e1.hasTag<TPlayer>())) return CollisionType::Nothing;
    if ( (e2.hasTag<TMechanic>() || e1.hasTag<TMechanic>() ) && ( e2.hasTag<TPlayer>() || e1.hasTag<TPlayer>())) return CollisionType::Abort;

    if ( ( e2.hasTag<TPlayer>() || e1.hasTag<TPlayer>()) && (e2.hasTag<TCamCollider>() || e1.hasTag<TCamCollider>()) ) return CollisionType::CamCollision;

    return CollisionType::Block;

}

void CollisionSystem::update(LevelManager& LM) const noexcept {
    // Primer foreach nos sirve para actualizar la poscion de los coliders
    LM.foreach<SCMPS,MP::TypeList<>>([](Entity&, CPhysics& p, CCollider& cc ) {    
        cc.worldPosition = p.position + cc.offset;
        cc.orientation = p.orientation;
        p.isGrounded = false;
    });
    //* Para prevenir bugs por la posicion en la que se ajustan las colisiones he decidido gestionar primero todas las de entidades afectadas por la gravedad (Las
    //* mas complejas) y luego las de los objetos estaticos. Impidiendo que estas pasen despues de haber comprobado la colision con el suelo/paredes ect.
    LM.foreach_pairs<SCMPS,MP::TypeList<TGravityAffected>,MP::TypeList<TGravityAffected>>([&LM,this](Entity& , CPhysics& p1, CCollider& cc1
                                ,    Entity& , CPhysics& p2, CCollider& cc2) 
    {   
        if ( !CollMath::calculateDistanceSquared(cc1.worldPosition,cc2.worldPosition, getMinDistance(cc1,cc2))) return;
        
 
            if ( CollMath::detectCollision(cc1,cc2) ) {
                if(cc1.type == CCollider::Type::CAPSULE)    HandleEntityCollision(cc1,p1,cc2,p2);
                else   HandleEntityCollision(cc2,p2,cc1,p1);
            }

            
                     
        

    });

    // Ahora recorremo por parejas las entidades con el componente CCollider
    LM.foreach_pairs<SCMPS,STAGS1,STAGS2>([&LM,this](Entity& e1, CPhysics& p1, CCollider& cc1
                                ,    Entity& e2, CPhysics& p2, CCollider& cc2) 
    {   
        if ( !CollMath::calculateDistanceSquared(cc1.worldPosition,cc2.worldPosition, getMinDistance(cc1,cc2))) return;
        
        if ( CollMath::detectCollision(cc1,cc2) ) {
            CollisionType type = analyzeCollision(e1,cc1,e2,cc2);

            if ( type == CollisionType::Abort )  return;   
                     
            LM.emit(ColisionEvent{e1.getID(), e2.getID()});
            switch (type)
            {
            case CollisionType::Block:
                if (!e1.hasTag<TMechanic>() ) {
                    p1.position.x() = p1.prevpos.x();
                    p1.position.x() = p1.prevpos.x();
                    p1.position.z() = p1.prevpos.z();
                    cc1.worldPosition.x() = p1.prevpos.x() + cc1.offset.x();
                    cc1.worldPosition.z() = p1.prevpos.z() + cc1.offset.z();
                    p1.v_linear = 0;

                }
                if (!e2.hasTag<TMechanic>()) {

                    p2.position.x() = p2.prevpos.x();
                    p2.position.z() = p2.prevpos.z();    
                    cc2.worldPosition.x() = p2.prevpos.x() + cc2.offset.x();
                    cc2.worldPosition.z() = p2.prevpos.z() + cc2.offset.z(); 
                    p2.v_linear = 0;
                }
                break;
            case CollisionType::Ground:
                if (e1.hasTag<TGravityAffected>()) HandlePlataformColl(cc1,p1,cc2);
                else if (e2.hasTag<TGravityAffected>()) HandlePlataformColl(cc2,p2,cc1);
                    
                
                break;
            case CollisionType::Destroy:
                if (e1.hasTag<TDestroyable>()) LM.addEntity2Delete(e1.getID());
                else LM.addEntity2Delete(e2.getID());
                break;

            case CollisionType::Dead:

            
            break;
            case CollisionType::CamCollision:
            {
                auto& cam = LM.getSinglentonCMP<CCam>();
                cam.goingUp = true;
                break;
            }

            case CollisionType::Trigger:
                DEBUG_LOG("Trigger");
                if (e1.hasTag<TPlayer>() && e2.hasComponent<CTrigger>()) {
                    LM.getComponent<CTrigger>(e2).onEnter();
                    LM.addEntity2Delete(e2.getID());
                }else if (e2.hasTag<TPlayer>() && e1.hasComponent<CTrigger>()) {
                    LM.getComponent<CTrigger>(e1).onEnter();
                    LM.addEntity2Delete(e1.getID());
                }
                
                break;
            default:
                // Gestionada por otro sistema
                break;

            }
        }

    });

}