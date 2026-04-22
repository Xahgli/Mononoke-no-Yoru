#include "phy.hpp"
#include <math.h>
#include "../vec3d.hpp"


namespace PHY {

    vec3D<float> calcPos(const CPhysics& p, const CCollider& c) {
        // Obtener la posición real del colisionador
        vec3D<float> collider_center = p.position + c.offset;

        // Dirección de disparo
        vec3D<float> direction = { std::cos(p.orientation), 0.0f, std::sin(p.orientation) };

        // Margen para evitar colisión
        float margin = 2.0f;

        // Posición final de la bala
        return collider_center + direction * (c.radius + margin);
    }



    
    float getOrientation(const vec3D<float> pos1,const vec3D<float> pos2) {
        // Vector de dirección
        float dx = pos2.x() - pos1.x();
        float dy = pos2.z() - pos1.z();

        // Calcular el ángulo usando atan2
        float angle = std::atan2(dy, dx); // Convertir a grados


        return angle;

    }

    float distance3D(const vec3D<float> p1, const vec3D<float> p2) {
        return std::sqrt( std::pow(p2.x() - p1.x(),2) +
                        std::pow(p2.y() - p1.y(),2) +
                        std::pow(p2.z() - p1.z(),2));
    }
    
};