#include "physics.h"

#include <cmath>
#include <algorithm>

vec3D<float> calculateCollisionPoint_OBB_AABB(const vec3D<float>& posAABB, const CCollider& , 
                                              const vec3D<float>& , const CCollider& obb) {
    vec3D<float> closestPoint = posAABB;

    for (const auto& plane : obb.obb.planes) {
        float distance = (closestPoint.dotProduct(plane.normal) - plane.d);
        closestPoint = closestPoint - (plane.normal * distance);
    }

    return closestPoint;
}

vec3D<float> calculateCollisionNormal_OBB_AABB(const vec3D<float>& collisionPoint, const CCollider& obb) {
    vec3D<float> bestNormal;
    float minDistance = std::numeric_limits<float>::max();

    for (const auto& plane : obb.obb.planes) {
        float distance = std::abs(collisionPoint.dotProduct(plane.normal) - plane.d);
        if (distance < minDistance) {
            minDistance = distance;
            bestNormal = plane.normal;
        }
    }

    return bestNormal.normalized();
}



void PhysicsSystem::init(LevelManager& LM) noexcept {

    // Controla el empuje y los rebotes de los objetos TDragable
    LM.suscribirse<ColisionEvent>([&LM, this](ColisionEvent const& event) {
        auto e1 { LM.getEntityById(event.id1) };
        auto e2 { LM.getEntityById(event.id2) };

        if ( !e1 || !e2 ) return;
        

        // Determinamos cuál es cual
        Entity* push = nullptr;
        Entity* tobepush = nullptr;

        if (e1->get().hasTag<TPush>() && e2->get().hasTag<TDraggable>()) { push = &e1->get(); tobepush = &e2->get(); }
        else if (e2->get().hasTag<TPush>() && e1->get().hasTag<TDraggable>()) { push = &e2->get(); tobepush = &e1->get(); }

        // Si ninguno es lo que interesa, nos vamos
        if (push) {
            // Aplicar el push
            float const newdir  = LM.getComponent<CPhysics>(*push).orientation; 
            auto& tobepushPHY  = LM.getComponent<CPhysics>(*tobepush); 
    
            tobepushPHY.orientation = newdir;
            tobepushPHY.v_linear = tobepushPHY.KMaxVLin;
            
            // Eliminar la etiqueta para que no meta push cada frame
            push->eraseTag<TPush>();
            return;
        }
        if (e1->get().hasTag<TDraggable>() && (e2->get().hasTag<TWall>() || e2->get().hasTag<TBounce>())) { push = &e1->get(); tobepush = &e2->get(); }
        else if (e2->get().hasTag<TDraggable>() && (e1->get().hasTag<TWall>() || e1->get().hasTag<TBounce>())) { push = &e2->get(); tobepush = &e1->get(); }

        if (!push) return;
        if (push->hasTag<TBounce>() && tobepush->hasTag<TBounce>()) return;
        auto& p2 = LM.getComponent<CPhysics>(*push);
        auto& cc2 = LM.getComponent<CCollider>(*push);
        
        auto& p1 = LM.getComponent<CPhysics>(*tobepush);
        auto& cc1 = LM.getComponent<CCollider>(*tobepush);

        vec3D<float> collisionPoint{};
        vec3D<float> normal{};
        if ( cc1.type == CCollider::Type::AABB ) {
        // 1. Calcular el punto de colisión
        collisionPoint = calculateCollisionPoint(p2.position, cc2.size, p1.position, cc1.size);
        
        if ( p2.v_linear == 0) {
        p2.position = p2.prevpos;

            return;
        }
        // 2. Calcular la normal de la colisión
        normal = (p2.position - collisionPoint).normalized();
        }else if ( cc1.type == CCollider::Type::OBB)  { 
            // 1. Calcular el punto de colisión
            collisionPoint = calculateCollisionPoint_OBB_AABB(p2.position, cc2, p1.position, cc1);
            // 2. Calcular la normal de la colisión
            normal = calculateCollisionNormal_OBB_AABB(collisionPoint, cc1);
        }
        // 3. Reflejar la velocidad
        float dotProduct = p2.velocitys.dotProduct(normal);
        p2.velocitys = p2.velocitys - (2 * dotProduct * normal);

        // 4. Ajustar la velocidad en funcion del cociente de restitucion
        p2.v_linear *= p2.restitution;

        // Asegurarse de que la orientación esté en el rango adecuado
        if (p2.orientation > 2 * std::numbers::pi) p2.orientation -= 2 * std::numbers::pi;
        if (p2.orientation < -2 * std::numbers::pi) p2.orientation += 2 * std::numbers::pi;
        // **Nuevo paso:** Recalcular la orientación para que refleje la nueva dirección de la velocidad
        p2.orientation = std::atan2(p2.velocitys.z(), p2.velocitys.x());
        
        p2.position = p2.prevpos;
        
    });




}

vec3D<float> PhysicsSystem::calculateCollisionPoint(const vec3D<float>& pos1, const vec3D<float>& size1, 
                                     const vec3D<float>& pos2, const vec3D<float>& size2) {
    vec3D<float> min1 = pos1 - (size1 * 0.5f);
    vec3D<float> max1 = pos1 + (size1 * 0.5f);
    
    vec3D<float> min2 = pos2 - (size2 * 0.5f);
    vec3D<float> max2 = pos2 + (size2 * 0.5f);

    vec3D<float> collisionPoint = pos1; // Inicialmente, la posición del objeto 1

    // Determinar el eje donde ocurrió la colisión más fuerte
    float overlapX = std::min(max1.x(), max2.x()) - std::max(min1.x(), min2.x());
    float overlapZ = std::min(max1.z(), max2.z()) - std::max(min1.z(), min2.z());

    if (overlapX < overlapZ) {
        // Colisión en el eje X, ajustar el punto de colisión en X
        if (pos1.x() > pos2.x()) collisionPoint.x() = max2.x(); // Choca con el lado derecho del otro AABB
        else                     collisionPoint.x() = min2.x(); // Choca con el lado izquierdo
    } else {
        // Colisión en el eje Z, ajustar el punto de colisión en Z
        if (pos1.z() > pos2.z()) collisionPoint.z() = max2.z(); // Choca con la parte superior
        else                     collisionPoint.z() = min2.z(); // Choca con la parte inferior
    }

    return collisionPoint;
}



void PhysicsSystem::update(LevelManager& LM, float const dt) const noexcept{

        auto update_one_entity = [&](Entity& e, CPhysics& p) {  
            if ( p.rooted ) return;
            //-------------------------------------------------------------------
            // Logica para realizar el salto del jugador
            //-------------------------------------------------------------------
            if(p.isJumping && p.isGrounded){
                p.velocitys.y() = salto;
                p.isGrounded = false;
                p.isJumping = false;
                
            }
            
            //-------------------------------------------------------------------
            // Logica para aplicar la gravedad
            //-------------------------------------------------------------------
            if(e.hasTag<TGravityAffected>() && !p.isGrounded){
                p.velocitys.y() += gravity * dt;
                //p.position.y() += p.velocitys.y() * getFrameTime();
            }
            //----------------------------------------------------------------------
            // v_linear (modulo del vector de velocidad)
            // v_angular (velocidad angular)
            p.orientation += dt * p.v_angular;
            if ( p.orientation > 2*std::numbers::pi) p.orientation -= 2*std::numbers::pi;
            if ( p.orientation <    0) p.orientation += 2*std::numbers::pi;

            if (e.hasComponent<CState>() && LM.getComponent<CState>(e).currentState == State_t::Knock_Up){
            }else {

                p.velocitys.x() = ( p.v_linear * p.slowPer ) * std::cos( p.orientation );
                p.velocitys.z() = ( p.v_linear * p.slowPer ) * std::sin( p.orientation );
            }

            // v = at
            p.v_linear  += dt * p.a_linear;
            p.v_angular += dt * p.a_angular;
            p.v_linear   = std::clamp(p.v_linear, -p.KMaxVLin, p.KMaxVLin);
            p.v_angular  = std::clamp(p.v_angular, -p.kMaxAAng,p.kMaxAAng);
            
            // Drag
            auto drag { dt * std::fabs(p.v_linear) * p.kDrag };
            if ( p.v_linear > 0) p.v_linear -= drag;
            else                 p.v_linear += drag;
            
            
            // e = vt
            // v = at

           
            // guardar la posicion anterior antes de actualizarla
            p.prevpos = p.position;
            p.position += (dt * p.velocitys);

        };
        LM.foreach<SCMPs,STAGs>(update_one_entity);
    }