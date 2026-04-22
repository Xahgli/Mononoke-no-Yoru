#include "collisionmath.hpp"

#include <game/utils/vec3d.hpp>
#include <game/cmps/collisions.hpp>
#include <math.h>
#include <utility> 
#include <optional> 
#include <limits> // Para manejar valores mínimos y máximos

namespace CollMath {

    CCollider::OBB 
    calculateOBB(vec3D<float> position, float w, float h, float l, float orientation) {
        CCollider::OBB obb{};
        obb.Yrotation = orientation;
        // Calcular los ejes rotados
        obb.axes[0] = {std::cos(orientation), 0, std::sin(orientation)}; // Eje X rotado
        obb.axes[1] = {0, 1, 0};                                     // Eje Y fijo (no rota)
        obb.axes[2] = {-std::sin(orientation), 0, std::cos(orientation)}; // Eje Z rotado
        
        // Normalizar los ejes
        obb.axes[0] = obb.axes[0].normalized();
        obb.axes[1] = obb.axes[1].normalized();
        obb.axes[2] = obb.axes[2].normalized();

        // Precálculo de los vértices
        obb.vertices[0] = position + (obb.axes[0] * (w / 2)) + (obb.axes[1] * (h / 2)) + (obb.axes[2] * (l / 2));
        obb.vertices[1] = position - (obb.axes[0] * (w / 2)) + (obb.axes[1] * (h / 2)) + (obb.axes[2] * (l / 2));
        obb.vertices[2] = position + (obb.axes[0] * (w / 2)) - (obb.axes[1] * (h / 2)) + (obb.axes[2] * (l / 2));
        obb.vertices[3] = position - (obb.axes[0] * (w / 2)) - (obb.axes[1] * (h / 2)) + (obb.axes[2] * (l / 2));
        obb.vertices[4] = position + (obb.axes[0] * (w / 2)) + (obb.axes[1] * (h / 2)) - (obb.axes[2] * (l / 2));
        obb.vertices[5] = position - (obb.axes[0] * (w / 2)) + (obb.axes[1] * (h / 2)) - (obb.axes[2] * (l / 2));
        obb.vertices[6] = position + (obb.axes[0] * (w / 2)) - (obb.axes[1] * (h / 2)) - (obb.axes[2] * (l / 2));
        obb.vertices[7] = position - (obb.axes[0] * (w / 2)) - (obb.axes[1] * (h / 2)) - (obb.axes[2] * (l / 2));

        // Precálculo de los planos
        // Cada plano se define por su normal (eje) y un punto (uno de los vértices)
        obb.planes[0].normal = obb.axes[0]; // Plano positivo en X
        obb.planes[0].d = obb.planes[0].normal.dotProduct(obb.vertices[0]); // Distancia al origen
        obb.planes[1].normal = -obb.axes[0]; // Plano negativo en X
        obb.planes[1].d = obb.planes[1].normal.dotProduct(obb.vertices[1]);

        obb.planes[2].normal = obb.axes[1]; // Plano positivo en Y
        obb.planes[2].d = obb.planes[2].normal.dotProduct(obb.vertices[0]);
        obb.planes[3].normal = -obb.axes[1]; // Plano negativo en Y
        obb.planes[3].d = obb.planes[3].normal.dotProduct(obb.vertices[2]);

        obb.planes[4].normal = obb.axes[2]; // Plano positivo en Z
        obb.planes[4].d = obb.planes[4].normal.dotProduct(obb.vertices[0]);
        obb.planes[5].normal = -obb.axes[2]; // Plano negativo en Z
        obb.planes[5].d = obb.planes[5].normal.dotProduct(obb.vertices[4]);

        // Precálculo de proyecciones máximas y mínimas en los ejes locales
        for (int i = 0; i < 3; ++i) {
            float minProj = std::numeric_limits<float>::max();
            float maxProj = std::numeric_limits<float>::lowest();
            for (const auto& vertex : obb.vertices) {
                float proj = vertex.dotProduct(obb.axes[i]);
                minProj = std::min(minProj, proj);
                maxProj = std::max(maxProj, proj);
            }
            obb.minProj[i] = minProj;
            obb.maxProj[i] = maxProj;
        }
        return obb;
    }

    void
    recalculateOBB(CCollider& cc, float orientation, vec3D<float> position) {  
        auto w = cc.size.x();
        auto h = cc.size.y();
        auto l = cc.size.z();
        cc.worldPosition = position;       
        cc.type = CCollider::Type::OBB;
        CCollider::OBB obb{};
        obb.Yrotation = orientation;
        // Calcular los ejes rotados
        obb.axes[0] = {std::cos(orientation), 0, std::sin(orientation)}; // Eje X rotado
        obb.axes[1] = {0, 1, 0};                                     // Eje Y fijo (no rota)
        obb.axes[2] = {-std::sin(orientation), 0, std::cos(orientation)}; // Eje Z rotado
        
        // Normalizar los ejes
        obb.axes[0] = obb.axes[0].normalized();
        obb.axes[1] = obb.axes[1].normalized();
        obb.axes[2] = obb.axes[2].normalized();

        // Precálculo de los vértices
        obb.vertices[0] = cc.worldPosition + (obb.axes[0] * (w / 2)) + (obb.axes[1] * (h / 2)) + (obb.axes[2] * (l / 2));
        obb.vertices[1] = cc.worldPosition - (obb.axes[0] * (w / 2)) + (obb.axes[1] * (h / 2)) + (obb.axes[2] * (l / 2));
        obb.vertices[2] = cc.worldPosition + (obb.axes[0] * (w / 2)) - (obb.axes[1] * (h / 2)) + (obb.axes[2] * (l / 2));
        obb.vertices[3] = cc.worldPosition - (obb.axes[0] * (w / 2)) - (obb.axes[1] * (h / 2)) + (obb.axes[2] * (l / 2));
        obb.vertices[4] = cc.worldPosition + (obb.axes[0] * (w / 2)) + (obb.axes[1] * (h / 2)) - (obb.axes[2] * (l / 2));
        obb.vertices[5] = cc.worldPosition - (obb.axes[0] * (w / 2)) + (obb.axes[1] * (h / 2)) - (obb.axes[2] * (l / 2));
        obb.vertices[6] = cc.worldPosition + (obb.axes[0] * (w / 2)) - (obb.axes[1] * (h / 2)) - (obb.axes[2] * (l / 2));
        obb.vertices[7] = cc.worldPosition - (obb.axes[0] * (w / 2)) - (obb.axes[1] * (h / 2)) - (obb.axes[2] * (l / 2));

        // Precálculo de los planos
        // Cada plano se define por su normal (eje) y un punto (uno de los vértices)
        obb.planes[0].normal = obb.axes[0]; // Plano positivo en X
        obb.planes[0].d = obb.planes[0].normal.dotProduct(obb.vertices[0]); // Distancia al origen
        obb.planes[1].normal = -obb.axes[0]; // Plano negativo en X
        obb.planes[1].d = obb.planes[1].normal.dotProduct(obb.vertices[1]);

        obb.planes[2].normal = obb.axes[1]; // Plano positivo en Y
        obb.planes[2].d = obb.planes[2].normal.dotProduct(obb.vertices[0]);
        obb.planes[3].normal = -obb.axes[1]; // Plano negativo en Y
        obb.planes[3].d = obb.planes[3].normal.dotProduct(obb.vertices[2]);

        obb.planes[4].normal = obb.axes[2]; // Plano positivo en Z
        obb.planes[4].d = obb.planes[4].normal.dotProduct(obb.vertices[0]);
        obb.planes[5].normal = -obb.axes[2]; // Plano negativo en Z
        obb.planes[5].d = obb.planes[5].normal.dotProduct(obb.vertices[4]);

        // Precálculo de proyecciones máximas y mínimas en los ejes locales
        for (int i = 0; i < 3; ++i) {
            float minProj = std::numeric_limits<float>::max();
            float maxProj = std::numeric_limits<float>::lowest();
            for (const auto& vertex : obb.vertices) {
                float proj = vertex.dotProduct(obb.axes[i]);
                minProj = std::min(minProj, proj);
                maxProj = std::max(maxProj, proj);
            }
            obb.minProj[i] = minProj;
            obb.maxProj[i] = maxProj;
        }

        // Asignar el OBB al collider
        cc.obb = obb;
    }

    bool 
    OBBOBBCollision(const CCollider& obb1C, const CCollider& obb2C) {

        auto obb1 = hasOBBData(obb1C) ? obb1C.obb : calculateOBB(obb1C.worldPosition, obb1C.size.x(), obb1C.size.y(), obb1C.size.z(), obb1C.orientation);
        auto obb2 = hasOBBData(obb2C) ? obb2C.obb : calculateOBB(obb2C.worldPosition, obb2C.size.x(), obb2C.size.y(), obb2C.size.z(), obb2C.orientation);

        // Ejes de separación: 3 ejes de cada OBB y los productos cruzados entre ellos
        vec3D<float> axes[15] = {
            obb1.axes[0], obb1.axes[1], obb1.axes[2], // Ejes del primer OBB
            obb2.axes[0], obb2.axes[1], obb2.axes[2], // Ejes del segundo OBB
            obb1.axes[0].crossProduct(obb2.axes[0]),
            obb1.axes[0].crossProduct(obb2.axes[1]),
            obb1.axes[0].crossProduct(obb2.axes[2]),
            obb1.axes[1].crossProduct(obb2.axes[0]),
            obb1.axes[1].crossProduct(obb2.axes[1]),
            obb1.axes[1].crossProduct(obb2.axes[2]),
            obb1.axes[2].crossProduct(obb2.axes[0]),
            obb1.axes[2].crossProduct(obb2.axes[1]),
            obb1.axes[2].crossProduct(obb2.axes[2])
        };
    
        // Probar cada eje de separación
        for (int i = 0; i < 15; ++i) {
            vec3D<float> axis = axes[i];
    
            // Si el eje es muy pequeño, ignorarlo (evitar errores numéricos)
            if (axis.lengthSQ() < 0.0001f) continue;
    
            axis = axis.normalized(); // Normalizar el eje
    
            // Proyectar ambos OBB en el eje
            float obb1Min = std::numeric_limits<float>::max();
            float obb1Max = std::numeric_limits<float>::lowest();
            for (const auto& vertex : obb1.vertices) {
                float projection = vertex.dotProduct(axis);
                obb1Min = std::min(obb1Min, projection);
                obb1Max = std::max(obb1Max, projection);
            }
    
            float obb2Min = std::numeric_limits<float>::max();
            float obb2Max = std::numeric_limits<float>::lowest();
            for (const auto& vertex : obb2.vertices) {
                float projection = vertex.dotProduct(axis);
                obb2Min = std::min(obb2Min, projection);
                obb2Max = std::max(obb2Max, projection);
            }
    
            // Verificar si hay separación en este eje
            if (obb1Max < obb2Min || obb2Max < obb1Min) {
                return false; // Separación encontrada, no hay colisión
            }
        }
    
        // Si no se encontró ningún eje de separación, hay colisión
        return true;
    }

    bool 
    detectSphereCapsuleCollision(const CCollider& sphere, const CCollider& capsule) {

    // Detecta si hay colisión entre una esfera y una cápsula
        // 1. Obtener la posición y el radio de la esfera
        vec3D<float> sphereCenter = sphere.worldPosition;
        float sphereRadius = sphere.radius;

        // 2. Obtener el segmento de la cápsula (sus puntos base y tope)
        vec3D<float> capsuleBase = {
            capsule.worldPosition.x(),
            capsule.worldPosition.y() - capsule.height / 2,
            capsule.worldPosition.z()
        };
        vec3D<float> capsuleTop = {
            capsule.worldPosition.x(),
            capsule.worldPosition.y() + capsule.height / 2,
            capsule.worldPosition.z()
        };
        float capsuleRadius = capsule.radius;

        // 3. Encontrar el punto más cercano en el segmento de la cápsula al centro de la esfera
        vec3D<float> closestPointOnCapsule = closestPointOnSegment(capsuleBase, capsuleTop, sphereCenter);

        // 4. Calcular la distancia entre la esfera y este punto más cercano
        float distanceSquared = (closestPointOnCapsule - sphereCenter).lengthSQ();

        // 5. Comparar la distancia con el radio combinado (al cuadrado para evitar usar sqrt)
        float combinedRadius = sphereRadius + capsuleRadius;
        float combinedRadiusSquared = combinedRadius * combinedRadius;

        // 6. Si la distancia está dentro del radio combinado, hay colisión
        return distanceSquared <= combinedRadiusSquared;
    }


    bool 
    detectAABBAABB(const CCollider& c1, const CCollider& c2) {
        return (c1.worldPosition.x() - c1.size.x() / 2.f <= c2.worldPosition.x() + c2.size.x() / 2.f &&
                c1.worldPosition.x() + c1.size.x() / 2.f >= c2.worldPosition.x() - c2.size.x() / 2.f &&
                c1.worldPosition.y() - c1.size.y() / 2.f <= c2.worldPosition.y() + c2.size.y() / 2.f &&
                c1.worldPosition.y() + c1.size.y() / 2.f >= c2.worldPosition.y() - c2.size.y() / 2.f &&
                c1.worldPosition.z() - c1.size.z() / 2.f <= c2.worldPosition.z() + c2.size.z() / 2.f &&
                c1.worldPosition.z() + c1.size.z() / 2.f >= c2.worldPosition.z() - c2.size.z() / 2.f);
    }

    bool 
    detectSphereAABBCollision(const CCollider& sphere, const CCollider& aabb) {
        vec3D<float> closestPoint = aabb.worldPosition;
        closestPoint.x() = std::clamp(sphere.worldPosition.x(), aabb.worldPosition.x() - aabb.size.x() / 2.f, aabb.worldPosition.x() + aabb.size.x() / 2.f);
        closestPoint.y() = std::clamp(sphere.worldPosition.y(), aabb.worldPosition.y() - aabb.size.y() / 2.f, aabb.worldPosition.y() + aabb.size.y() / 2.f);
        closestPoint.z() = std::clamp(sphere.worldPosition.z(), aabb.worldPosition.z() - aabb.size.z() / 2.f, aabb.worldPosition.z() + aabb.size.z() / 2.f);
        
        return (sphere.worldPosition - closestPoint).length() <= sphere.radius;
    }

    // Retorna el punto más cercano en un AABB a un punto dado
    vec3D<float> closestPointOnAABB(const vec3D<float>& point, const vec3D<float>& aabbMin, const vec3D<float>& aabbMax) {
        return {
            std::max(aabbMin.x(), std::min(point.x(), aabbMax.x())),
            std::max(aabbMin.y(), std::min(point.y(), aabbMax.y())),
            std::max(aabbMin.z(), std::min(point.z(), aabbMax.z()))
        };
    }


    // Retorna el punto más cercano en un segmento (p1, p2) a un punto dado
    vec3D<float> 
    closestPointOnSegment(const vec3D<float>& p1, const vec3D<float>& p2, const vec3D<float>& point) {
        vec3D<float> segment = p2 - p1;
        vec3D<float> toPoint = point - p1;

        float t = toPoint.dotProduct(segment) / segment.lengthSQ();
        t = std::max(0.0f, std::min(1.0f, t)); // Clampeamos t entre 0 y 1

        return p1 + segment * t; // Punto interpolado en el segmento
    }

    // Detecta si una cápsula colisiona con un AABB
bool capsuleAABBCollision(const CCollider& capsule, const CCollider& aabb) {


        vec3D<float> capsuleBase = {capsule.worldPosition.x(), capsule.worldPosition.y() - capsule.height / 2, capsule.worldPosition.z()};
        vec3D<float> capsuleTop = {capsule.worldPosition.x(), capsule.worldPosition.y() + capsule.height / 2, capsule.worldPosition.z()};
        vec3D<float> aabbMin = aabb.worldPosition - aabb.size * 0.5f;
        vec3D<float> aabbMax = aabb.worldPosition + aabb.size * 0.5f;

        vec3D<float> closestSegmentPoint = closestPointOnSegment(capsuleBase, capsuleTop, aabb.worldPosition);
        vec3D<float> closestAABBPoint = closestPointOnAABB(closestSegmentPoint, aabbMin, aabbMax);

        float dist2 = (closestSegmentPoint - closestAABBPoint).lengthSQ();
        float radius2 = capsule.radius * capsule.radius;
        return dist2 <= radius2 + 0.0001f; // Tolerancia añadida
    
    return dist2 <= (capsule.radius * capsule.radius); // Si está dentro del radio, hay colisión
    }

    bool 
    checkCollisionY(float posY1, float sizeY1, float posY2, float sizeY2) {
        // Obtener las posiciones en el eje Y considerando el offset
        float y1Min = posY1 - sizeY1 / 2.0f;
        float y1Max = posY1 + sizeY1 / 2.0f;

        float y2Min = posY2 - sizeY2/ 2.0f;
        float y2Max = posY2 + sizeY2/ 2.0f;

        // Comprobar si hay superposición en el eje Y
        return (y1Max >= y2Min) && (y2Max >= y1Min);
    }


    bool 
    OBBSphereCollision(const CCollider& obbC, const CCollider& sphere) {

        // Obtener el OBB 
        auto obb = hasOBBData(obbC) ? obbC.obb : calculateOBB(obbC.worldPosition, obbC.size.x(), obbC.size.y(), obbC.size.z(), obbC.orientation);
        // Obtener el centro de la esfera
        vec3D<float> sphereCenter = sphere.worldPosition;
    
        // Proyectar el centro de la esfera en el espacio local del OBB
        vec3D<float> closestPoint = obbC.worldPosition;
    
        for (int i = 0; i < 3; ++i) {
            // Proyección del vector desde el centro del OBB al centro de la esfera en el eje del OBB
            float projection = (sphereCenter - obbC.worldPosition).dotProduct(obb.axes[i]);
    
            // Clampear la proyección dentro de las dimensiones del OBB
            projection = std::clamp(projection, -obbC.size[i] / 2.0f, obbC.size[i] / 2.0f);
    
            // Sumar la contribución del eje al punto más cercano
            closestPoint += obb.axes[i] * projection;
        }
    
        // Calcular la distancia entre el punto más cercano en el OBB y el centro de la esfera
        float distanceSquared = (closestPoint - sphereCenter).lengthSQ();
    
        // Comparar la distancia con el radio de la esfera
        return distanceSquared <= (sphere.radius * sphere.radius);
    }

    bool 
    detectCollision(const CCollider& c1, const CCollider& c2) {


        if (c1.type == CCollider::Type::SPHERE && c2.type == CCollider::Type::CAPSULE) {
            // Colisión entre esfera y capsula
            return detectSphereCapsuleCollision(c1, c2);
        }
        else if (c1.type == CCollider::Type::CAPSULE && c2.type == CCollider::Type::SPHERE) {
            // Colisión entre esfera y capsula
            return detectSphereCapsuleCollision(c2, c1);
        }
        else if (c1.type == CCollider::Type::SPHERE && c2.type == CCollider::Type::AABB) {
            // Colisión entre dos AABBs
            return detectSphereAABBCollision(c1, c2);
        }
        else if (c1.type == CCollider::Type::AABB && c2.type == CCollider::Type::SPHERE) {
            // Colisión entre esfera y AABB
            return detectSphereAABBCollision(c2, c1);
        }
        else if (c1.type == CCollider::Type::AABB && c2.type == CCollider::Type::AABB) {
            // Colisión entre dos AABBs
            return detectAABBAABB(c1, c2);
        }
        else if (c1.type == CCollider::Type::OBB && c2.type == CCollider::Type::AABB) {
            // Colisión entre esfera y AABB
            return OBBAABBCollision(c1, c2);
        }
        else if (c1.type == CCollider::Type::AABB && c2.type == CCollider::Type::OBB) {
            // Colisión entre AABB y esfera (simétrica)
            return OBBAABBCollision(c2, c1);
        }
        else if (c1.type == CCollider::Type::CAPSULE && c2.type == CCollider::Type::CAPSULE) {
            // Colisión entre dos cápsulas
            return capsuleCapsuleCollision(c1, c2);
        }
        else if (c1.type == CCollider::Type::CAPSULE && c2.type == CCollider::Type::AABB) {
            // Colisión entre cápsula y AABB
            return capsuleAABBCollision(c1, c2);
        }
        else if (c1.type == CCollider::Type::AABB && c2.type == CCollider::Type::CAPSULE) {
            // Colisión entre AABB y cápsula (simétrica)
            return capsuleAABBCollision(c2, c1);
        }
        else if (c1.type == CCollider::Type::OBB && c2.type == CCollider::Type::CAPSULE) {
            // Colisión entre esfera y cápsula (simétrica)
            return OBBCapsuleCollision(c1, c2);
        }
        else if (c1.type == CCollider::Type::CAPSULE && c2.type == CCollider::Type::OBB) {
            // Colisión entre esfera y cápsula (simétrica)
            return OBBCapsuleCollision(c2, c1);
        }
        else if (c1.type == CCollider::Type::SPHERE && c2.type == CCollider::Type::OBB) {
            // Colisión entre esfera y cápsula (simétrica)
            return OBBSphereCollision(c2, c1);
        }
        else if (c1.type == CCollider::Type::OBB && c2.type == CCollider::Type::SPHERE) {
            // Colisión entre esfera y cápsula (simétrica)
            return OBBSphereCollision(c2, c1);
        }
        else if (c1.type == CCollider::Type::OBB && c2.type == CCollider::Type::OBB) {
            // Colisión entre esfera y cápsula (simétrica)
            return OBBOBBCollision(c2, c1);
        }
        else if (c1.type == CCollider::Type::OBB && c2.type == CCollider::Type::OBB) {
            // Colisión entre esfera y cápsula (simétrica)
            return OBBOBBCollision(c2, c1);
        }
        

        return false;
    }

    std::pair<float,float> 
    getBaseAndTop(CCollider const& collider) {
        float base = 0.0f;
        float top = 0.0f;

        switch (collider.type) {
            case CCollider::Type::SPHERE: {
                // Para colisiones esféricas
                base = collider.worldPosition.y() - collider.radius;
                top = collider.worldPosition.y() + collider.radius;
                break;
            }
            case CCollider::Type::AABB: {
                // Para cubos (AABB)
                base = collider.worldPosition.y() - collider.size.y() / 2;
                top = collider.worldPosition.y() + collider.size.y() / 2;
                break;
            }
            case CCollider::Type::OBB: {
                // Para cubos (OBB)
                base = collider.worldPosition.y() - collider.size.y() / 2;
                top = collider.worldPosition.y() + collider.size.y() / 2;
                break;
            }
            case CCollider::Type::CAPSULE: {
                // Para cápsulas
                base = collider.worldPosition.y() - collider.height / 2 - collider.radius;
                top = collider.worldPosition.y() + collider.height / 2 + collider.radius;
                break;
            }
            default:
                throw std::invalid_argument("Tipo de colisionador no reconocido.");
        }

        return {base, top};
    }

   std::optional<vec3D<float>> 
   computeMTV(const CCollider& c1, const CCollider& c2)  {
    // OBB - Cápsula (y viceversa)
    if ((c1.type == CCollider::Type::OBB && c2.type == CCollider::Type::CAPSULE) ||
        (c1.type == CCollider::Type::CAPSULE && c2.type == CCollider::Type::OBB)) {
        const CCollider& obbC = (c1.type == CCollider::Type::OBB) ? c1 : c2;
        const CCollider& capsule = (c1.type == CCollider::Type::CAPSULE) ? c1 : c2;

        vec3D<float> capsuleBase = { capsule.worldPosition.x(), capsule.worldPosition.y() - capsule.height / 2, capsule.worldPosition.z() };
        vec3D<float> capsuleTop = { capsule.worldPosition.x(), capsule.worldPosition.y() + capsule.height / 2, capsule.worldPosition.z() };
        vec3D<float> capsuleAxis = (capsuleTop - capsuleBase).normalized();

        // Asegurar que el OBB tenga datos
        CCollider::OBB obb = hasOBBData(obbC) ? obbC.obb : calculateOBB(obbC.worldPosition, obbC.size.x(), obbC.size.y(), obbC.size.z(), obbC.orientation);

        // Ejes de separación: 3 del OBB, 1 de la cápsula y los productos cruzados
        vec3D<float> axes[7] = {
            obb.axes[0], obb.axes[1], obb.axes[2], // Ejes del OBB
            capsuleAxis,                           // Eje de la cápsula
            obb.axes[0].crossProduct(capsuleAxis),
            obb.axes[1].crossProduct(capsuleAxis),
            obb.axes[2].crossProduct(capsuleAxis)
        };

        float minOverlap = std::numeric_limits<float>::max();
        vec3D<float> mtvAxis;

        // Probar cada eje de separación
        for (int i = 0; i < 7; ++i) {
            vec3D<float> axis = axes[i];
            if (axis.lengthSQ() < 0.0001f) continue; // Ignorar ejes degenerados

            axis = axis.normalized(); // Normalizar el eje

            // Proyección del OBB
            float obbMin, obbMax;
            if (i < 3) { // Ejes principales del OBB
                obbMin = obb.minProj[i];
                obbMax = obb.maxProj[i];
            } else { // Otros ejes
                obbMin = std::numeric_limits<float>::max();
                obbMax = std::numeric_limits<float>::lowest();
                for (const auto& vertex : obb.vertices) {
                    float projection = vertex.dotProduct(axis);
                    obbMin = std::min(obbMin, projection);
                    obbMax = std::max(obbMax, projection);
                }
            }

            // Proyección de la cápsula
            float capsuleMin = std::min(capsuleBase.dotProduct(axis), capsuleTop.dotProduct(axis)) - capsule.radius;
            float capsuleMax = std::max(capsuleBase.dotProduct(axis), capsuleTop.dotProduct(axis)) + capsule.radius;

            // Verificar si hay separación
            if (obbMax < capsuleMin || capsuleMax < obbMin) {
                return std::nullopt; // Separación detectada, no hay colisión
            }

            // Calcular solapamiento
            float overlap = std::min(obbMax, capsuleMax) - std::max(obbMin, capsuleMin);
            if (overlap < minOverlap) {
                minOverlap = overlap;
                mtvAxis = axis;
            }
        }

        // Devolver el MTV (eje con el menor solapamiento escalado por el solapamiento)
        return mtvAxis * minOverlap;
    }


    // Cápsula - Cápsula
    if (c1.type == CCollider::Type::CAPSULE && c2.type == CCollider::Type::CAPSULE) {
        vec3D<float> capsule1Base = {c1.worldPosition.x(), c1.worldPosition.y() - c1.height / 2, c1.worldPosition.z()};
        vec3D<float> capsule1Top = {c1.worldPosition.x(), c1.worldPosition.y() + c1.height / 2, c1.worldPosition.z()};

        vec3D<float> capsule2Base = {c2.worldPosition.x(), c2.worldPosition.y() - c2.height / 2, c2.worldPosition.z()};
        vec3D<float> capsule2Top = {c2.worldPosition.x(), c2.worldPosition.y() + c2.height / 2, c2.worldPosition.z()};

        // Encuentra los puntos más cercanos entre ambos segmentos de las cápsulas
        vec3D<float> closestOnCapsule1 = closestPointOnSegment(capsule1Base, capsule1Top, capsule2Base);
        vec3D<float> closestOnCapsule2 = closestPointOnSegment(capsule2Base, capsule2Top, closestOnCapsule1);

        // Calcula la diferencia entre los puntos más cercanos
        vec3D<float> diff = closestOnCapsule1 - closestOnCapsule2;
        float distSquared = diff.lengthSQ();
        float combinedRadius = c1.radius + c2.radius;
        float combinedRadiusSquared = combinedRadius * combinedRadius;


        // Detecta si hay solapamiento (colisión)
        if (distSquared < combinedRadiusSquared) {
            float overlap = combinedRadius - std::sqrt(distSquared);
            return diff.normalized() * overlap;
        }
    }


// AABB - Cápsula (y viceversa)
if ((c1.type == CCollider::Type::AABB && c2.type == CCollider::Type::CAPSULE) ||
    (c1.type == CCollider::Type::CAPSULE && c2.type == CCollider::Type::AABB)) {
    const CCollider& aabb = (c1.type == CCollider::Type::AABB) ? c1 : c2;
    const CCollider& capsule = (c1.type == CCollider::Type::CAPSULE) ? c1 : c2;

    // Definir extremos del segmento de la cápsula
    vec3D<float> capsuleBase = {capsule.worldPosition.x(), capsule.worldPosition.y() - capsule.height / 2, capsule.worldPosition.z()};
    vec3D<float> capsuleTop  = {capsule.worldPosition.x(), capsule.worldPosition.y() + capsule.height / 2, capsule.worldPosition.z()};

    // Definir límites del AABB
    vec3D<float> aabbMin = aabb.worldPosition - aabb.size * 0.5f;
    vec3D<float> aabbMax = aabb.worldPosition + aabb.size * 0.5f;

    // Buscar el punto más cercano del segmento de la cápsula al AABB
    // Buscamos el punto del segmento más cercano al AABB (puede estar fuera del AABB)
    vec3D<float> closestOnSegment = closestPointOnSegment(capsuleBase, capsuleTop, 
        closestPointOnAABB(capsuleBase, aabbMin, aabbMax));
    // Ahora buscamos el punto más cercano del AABB a ese punto del segmento
    vec3D<float> closestOnAABB = closestPointOnAABB(closestOnSegment, aabbMin, aabbMax);

    // Vector de penetración
    vec3D<float> diff = closestOnSegment - closestOnAABB;
    float distSquared = diff.lengthSQ();
    float radius = capsule.radius;

    if (distSquared < radius * radius) {
        float dist = std::sqrt(distSquared);
        float overlap = radius - dist;
        // Si el segmento está completamente dentro del AABB, diff puede ser cero
        // En ese caso, empuja en la dirección más corta hacia afuera del AABB
        if (dist < 1e-6f) {
            // Calcula la distancia mínima a cada cara del AABB
            vec3D<float> center = (aabbMin + aabbMax) * 0.5f;
            vec3D<float> local = closestOnSegment - center;
            vec3D<float> half = (aabbMax - aabbMin) * 0.5f;
            float minPush = std::numeric_limits<float>::max();
            vec3D<float> pushDir{0,0,0};
            for (int i = 0; i < 3; ++i) {
                float d = half[i] - std::abs(local[i]);
                if (d < minPush) {
                    minPush = d;
                    pushDir = vec3D<float>{0,0,0};
                    if (i == 0) pushDir.x() = (local.x() > 0) ? 1.0f : -1.0f;
                    if (i == 1) pushDir.y() = (local.y() > 0) ? 1.0f : -1.0f;
                    if (i == 2) pushDir.z() = (local.z() > 0) ? 1.0f : -1.0f;
                }
            }
            return pushDir.normalized() * (overlap + minPush);
        }
        return diff.normalized() * overlap;
    }
}
    // AABB - AABB
    if (c1.type == CCollider::Type::AABB && c2.type == CCollider::Type::AABB) {
        vec3D<float> aabb1Min = c1.worldPosition - c1.size * 0.5f;
        vec3D<float> aabb1Max = c1.worldPosition + c1.size * 0.5f;

        vec3D<float> aabb2Min = c2.worldPosition - c2.size * 0.5f;
        vec3D<float> aabb2Max = c2.worldPosition + c2.size * 0.5f;

        vec3D<float> overlapMin = vec3D<float>::max(aabb1Min, aabb2Min);
        vec3D<float> overlapMax = vec3D<float>::min(aabb1Max, aabb2Max);

        if (overlapMin.x() < overlapMax.x() && overlapMin.y() < overlapMax.y() && overlapMin.z() < overlapMax.z()) {
            vec3D<float> overlap = overlapMax - overlapMin;
            // Encuentra el eje con el menor solapamiento
            if (overlap.x() < overlap.y() && overlap.x() < overlap.z()) {
                return vec3D<float>{(aabb1Max.x() < aabb2Max.x() ? -1 : 1) * overlap.x(), 0, 0};
            } else if (overlap.y() < overlap.z()) {
                return vec3D<float>{0, (aabb1Max.y() < aabb2Max.y() ? -1 : 1) * overlap.y(), 0};
            } else {
                return vec3D<float>{0, 0, (aabb1Max.z() < aabb2Max.z() ? -1 : 1) * overlap.z()};
            }
        }
    }

    return std::nullopt;
}

    // Detecta si dos cápsulas colisionan
    bool 
    capsuleCapsuleCollision(const CCollider& capsule1, const CCollider& capsule2) {
        // Posiciones base y superior de ambas cápsulas
        vec3D<float> capsule1Base = {
            capsule1.worldPosition.x(),
            capsule1.worldPosition.y() - capsule1.height / 2,
            capsule1.worldPosition.z()
        };
        vec3D<float> capsule1Top = {
            capsule1.worldPosition.x(),
            capsule1.worldPosition.y() + capsule1.height / 2,
            capsule1.worldPosition.z()
        };

        vec3D<float> capsule2Base = {
            capsule2.worldPosition.x(),
            capsule2.worldPosition.y() - capsule2.height / 2,
            capsule2.worldPosition.z()
        };
        vec3D<float> capsule2Top = {
            capsule2.worldPosition.x(),
            capsule2.worldPosition.y() + capsule2.height / 2,
            capsule2.worldPosition.z()
        };

        // Encontrar el punto más cercano en el segmento de cada cápsula al otro segmento
        vec3D<float> closestOnCapsule1 = closestPointOnSegment(capsule1Base, capsule1Top, capsule2Base);
        vec3D<float> closestOnCapsule2 = closestPointOnSegment(capsule2Base, capsule2Top, closestOnCapsule1);

        // Volver a calcular el punto más cercano en la cápsula 1 con la referencia de cápsula 2
        closestOnCapsule1 = closestPointOnSegment(capsule1Base, capsule1Top, closestOnCapsule2);

        // Calcular la distancia al cuadrado entre los puntos más cercanos
        float dist2 = (closestOnCapsule1 - closestOnCapsule2).lengthSQ();

        // Sumar los radios de ambas cápsulas
        float combinedRadius = capsule1.radius + capsule2.radius;
        float combinedRadius2 = combinedRadius * combinedRadius;

        // Comprobar si la distancia al cuadrado es menor o igual al radio combinado al cuadrado
        return dist2 <= combinedRadius2;
    }


    bool 
    OBBCapsuleCollision(const CCollider& obbC, const CCollider& capsule) {
        vec3D<float> capsuleBase = { capsule.worldPosition.x(), capsule.worldPosition.y() - capsule.height / 2, capsule.worldPosition.z() };
        vec3D<float> capsuleTop = { capsule.worldPosition.x(), capsule.worldPosition.y() + capsule.height / 2, capsule.worldPosition.z() };
        vec3D<float> capsuleAxis = (capsuleTop - capsuleBase).normalized();

        // Asegurar que el obb tenga datos
        CCollider::OBB obb = hasOBBData(obbC) ? obbC.obb : calculateOBB(obbC.worldPosition  , obbC.size.x()
                                                                                            , obbC.size.y()
                                                                                            , obbC.size.z() 
                                                                                            , obbC.orientation);

        vec3D<float> axes[7] = { 
            obb.axes[0], obb.axes[1], obb.axes[2], 
            capsuleAxis,
            obb.axes[0].crossProduct(capsuleAxis),
            obb.axes[1].crossProduct(capsuleAxis),
            obb.axes[2].crossProduct(capsuleAxis)
        };

        for (int i = 0; i < 7; ++i) {
            vec3D<float> axis = axes[i];
            if (axis.lengthSQ() < 0.0001f) continue;

            float obbMin, obbMax;
            if (i < 3) { 
                obbMin = obb.minProj[i]; 
                obbMax = obb.maxProj[i];
            } else {
                obbMin = std::numeric_limits<float>::max();
                obbMax = std::numeric_limits<float>::lowest();
                for (const auto& vertex : obb.vertices) {
                    float projection = vertex.dotProduct(axis);
                    obbMin = std::min(obbMin, projection);
                    obbMax = std::max(obbMax, projection);
                }
            }

            float capsuleMin = std::min(capsuleBase.dotProduct(axis), capsuleTop.dotProduct(axis)) - capsule.radius;
            float capsuleMax = std::max(capsuleBase.dotProduct(axis), capsuleTop.dotProduct(axis)) + capsule.radius;

            if (obbMax < capsuleMin || capsuleMax < obbMin) {
                return false; // Separación detectada
            }
        }

        return true; // Colisión detectada
    }


    bool 
    OBBAABBCollision(const CCollider& obbC, const CCollider& aabb) {
        // Calcular los límites del AABB
        vec3D<float> aabbMin = aabb.worldPosition - aabb.size * 0.5f;
        vec3D<float> aabbMax = aabb.worldPosition + aabb.size * 0.5f;

        // Asegurar que el obb tenga datos
        CCollider::OBB obb = hasOBBData(obbC) ? obbC.obb : calculateOBB(obbC.worldPosition  , obbC.size.x()
                                                                                            , obbC.size.y()
                                                                                            , obbC.size.z() 
                                                                                            , obbC.orientation);

        // Calcular los 8 vértices del AABB
        vec3D<float> aabbVertices[8] = {
            {aabbMin.x(), aabbMin.y(), aabbMin.z()},
            {aabbMax.x(), aabbMin.y(), aabbMin.z()},
            {aabbMin.x(), aabbMax.y(), aabbMin.z()},
            {aabbMax.x(), aabbMax.y(), aabbMin.z()},
            {aabbMin.x(), aabbMin.y(), aabbMax.z()},
            {aabbMax.x(), aabbMin.y(), aabbMax.z()},
            {aabbMin.x(), aabbMax.y(), aabbMax.z()},
            {aabbMax.x(), aabbMax.y(), aabbMax.z()}
        };

        // Ejes de separación: 3 del OBB, 3 del AABB y los cruces
        vec3D<float> axes[15] = {
            obb.axes[0], obb.axes[1], obb.axes[2],  // Ejes del OBB
            {1, 0, 0}, {0, 1, 0}, {0, 0, 1},                   // Ejes del AABB
            obb.axes[0].crossProduct({1, 0, 0}),
            obb.axes[0].crossProduct({0, 1, 0}),
            obb.axes[0].crossProduct({0, 0, 1}),
            obb.axes[1].crossProduct({1, 0, 0}),
            obb.axes[1].crossProduct({0, 1, 0}),
            obb.axes[1].crossProduct({0, 0, 1}),
            obb.axes[2].crossProduct({1, 0, 0}),
            obb.axes[2].crossProduct({0, 1, 0}),
            obb.axes[2].crossProduct({0, 0, 1})
        };

        // Proyecciones en cada eje
        for (int i = 0; i < 15; ++i) {
            vec3D<float> axis = axes[i];
            if (axis.lengthSQ() < 0.0001f) continue; // Ignorar ejes degenerados

            // Proyección del OBB
            float obbMin = std::numeric_limits<float>::max();
            float obbMax = std::numeric_limits<float>::lowest();
            for (const auto& vertex : obb.vertices) {
                float projection = vertex.dotProduct(axis);
                obbMin = std::min(obbMin, projection);
                obbMax = std::max(obbMax, projection);
            }

            // Proyección del AABB
            float aabbMinProj = std::numeric_limits<float>::max();
            float aabbMaxProj = std::numeric_limits<float>::lowest();
            for (const auto& vertex : aabbVertices) {
                float projection = vertex.dotProduct(axis);
                aabbMinProj = std::min(aabbMinProj, projection);
                aabbMaxProj = std::max(aabbMaxProj, projection);
            }

            // Comprobación de separación
            if (obbMax < aabbMinProj || aabbMaxProj < obbMin) {
                return false; // Separación detectada
            }
        }

        // Si no hay separación en ningún eje, hay colisión
        return true;
    }

    bool 
    calculateDistanceSquared(const vec3D<float>& p1, const vec3D<float>& p2, float R) {
        auto distancia2 = (p2 - p1).lengthSQ();  // Distancia al cuadrado
        auto R2 = R * R;  // Rango al cuadrado
        return distancia2 <= R2;
    }


    bool hasOBBData(CCollider const& obb) { return obb.obb.Yrotation != 0.f; }

}