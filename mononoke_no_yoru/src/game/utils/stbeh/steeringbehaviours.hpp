#pragma once


// Forward Declarations
template<typename t>
struct vec3D;
struct Point3D_t;
struct CPhysics;
struct LevelManger;
struct WanderState;

// Namespace for Steering Behaviours
namespace STBEH {

    // Steer struct
    struct Steer_t {
    float lineal  {0.f};
    float angular {0.f};
    constexpr bool operator==(Steer_t const&) const noexcept = default;
};

// Free functions
    float calculatePointDistance(Point3D_t const&, Point3D_t const&);
    float randomBinominal();
    void adjustAnglePiMinusPi(float&);

    bool detectAABBAABB(const CCollider& c1, vec3D<float> const pos, vec3D<float> const size);
    Point3D_t newValidFleeTarget(CPhysics const& phy, Point3D_t const& enemy, LevelManager& LM, vec3D<float> col, float, float);

    Steer_t velocity_match(CPhysics const&, float const, float const);
    Steer_t align(CPhysics const&, float const, float const);
    Steer_t face(CPhysics const&, Point3D_t, float const);
    Steer_t seek(CPhysics const&, Point3D_t const&, float const);
    Steer_t flee(CPhysics const&, Point3D_t const&, float const, LevelManager&, vec3D<float>);
    Steer_t persue(CPhysics const&, CPhysics const&, float const);
    Steer_t avoid(CPhysics const&, CPhysics const&, float const);
    Steer_t arrive(CPhysics const&, Point3D_t const&, float const, float const);
    Steer_t wandering(CPhysics const&, WanderState&, float);


};