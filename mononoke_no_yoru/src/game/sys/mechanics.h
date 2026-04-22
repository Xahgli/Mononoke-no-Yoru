#pragma once
#include "../types.hpp"
#include "../../engine/fabric.hpp"


struct MechanicsSystem{
    // Firma del sistema
    using SCMPS = MP::TypeList<CPhysics>;
    using STAGS = MP::TypeList<TMechanic>;

    float calcPos(const CPhysics&, const CRender&, const int) const noexcept;
    Point3D_t calcPos(const CPhysics&, float) const noexcept;
    float calcWidth(const CPhysics&, const float&) const noexcept;
    float calcHeigth(const CPhysics&, const float&) const noexcept;
    bool canAfford(float,float)const noexcept;
    vec3D<float> doDash(LevelManager&, CPhysics&, CCollider&) const noexcept;

    void update(LevelManager&, Fabrica&,float,FacadeMan& FM) const noexcept ;

};