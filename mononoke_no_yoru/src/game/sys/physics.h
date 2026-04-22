#pragma once

#include "../types.hpp"

struct PhysicsSystem {
    using SCMPs = MP::TypeList<CPhysics>;
    using STAGs = MP::TypeList<>;

    void init(LevelManager&) noexcept; 
    vec3D<float>calculateCollisionPoint(const vec3D<float>& pos1, const vec3D<float>& size1, 
                                     const vec3D<float>& pos2, const vec3D<float>& size2);
    void update(LevelManager&, const float) const noexcept;
    void realizarSalto(CPhysics&, const float) const noexcept;
private:
    constexpr static float distancia_salto {15};
    constexpr static float tiempo_salto {0.5};
    float gravity = (-2.0f * distancia_salto) / (tiempo_salto * tiempo_salto);
    float salto   = (2.0f * distancia_salto) / tiempo_salto;

    float alturaSuelo   { 0.0f};


};