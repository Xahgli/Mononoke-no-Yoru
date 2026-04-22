#pragma once

// Forward Declarations
template<typename t>
struct vec3D;
struct CCollider;
template<typename t1, typename t2>
struct pair;

namespace CollMath {

// Free functions
    CCollider::OBB calculateOBB(vec3D<float>, float, float, float, float); 

    void recalculateOBB(CCollider&, float, vec3D<float>);

    bool OBBSphereCollision(const CCollider&, const CCollider&);

    bool OBBOBBCollision(const CCollider&, const CCollider&);

    bool detectCollision(const CCollider&, const CCollider&);

    bool detectSphereCapsuleCollision(const CCollider& c1, const CCollider& c2);

    bool detectAABBAABB(const CCollider&, const CCollider&);

    bool detectSphereAABBCollision(const CCollider&, const CCollider&);

    vec3D<float> closestPointOnAABB(const vec3D<float>&, const vec3D<float>&, const vec3D<float>&);

    vec3D<float> closestPointOnSegment(const vec3D<float>&, const vec3D<float>&, const vec3D<float>&);

    bool capsuleAABBCollision(const CCollider&, const CCollider&);

    bool checkCollisionY(float, float, float, float);

    std::pair<float,float> getBaseAndTop(CCollider const&); 

    std::optional<vec3D<float>> computeMTV(const CCollider&, const CCollider&);

    bool capsuleCapsuleCollision(const CCollider&, const CCollider&);

    vec3D<float> closestPointOnSegmentForOBB(const vec3D<float>&, const vec3D<float>&, const vec3D<float>&);

    bool OBBCapsuleCollision(const CCollider&, const CCollider&); 

    bool OBBAABBCollision(const CCollider&, const CCollider&);

    bool calculateDistanceSquared(const vec3D<float>&, const vec3D<float>&, float);

    bool hasOBBData(CCollider const&);
    
    vec3D<float> closestPointOnOBB(const vec3D<float>& , const CCollider& );
};