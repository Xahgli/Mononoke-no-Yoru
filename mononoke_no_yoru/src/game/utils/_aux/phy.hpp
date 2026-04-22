#pragma once

// Forward Declarations
template<typename t>
struct vec3D;

namespace PHY{


    // Free functions
    vec3D<float> calcPos(const CPhysics&, const CCollider&);
    float getOrientation(const vec3D<float>,const vec3D<float>);
    float distance3D(const vec3D<float>, const vec3D<float>);
};