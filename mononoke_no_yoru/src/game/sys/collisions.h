#pragma once
#include "../types.hpp"

struct CollisionSystem {

    enum class CollisionType {
            Block 
        ,   Damage
        ,   Damage2Enemy
        ,   Bounce
        ,   Trigger
        ,   Ground
        ,   Bullet
        ,   Push
        ,   Destroy
        ,   Dead
        ,   Nothing
        ,   Abort
        ,   CamCollision
    };

    using SCMPS = MP::TypeList<CPhysics, CCollider>;
    using STAGS1 = MP::TypeList<TActiveCollider>;
    using STAGS2 = MP::TypeList<TPassiveCollider>;

    void HandleEntityCollision(CCollider&, CPhysics&, CCollider&, CPhysics&) const noexcept;
    void HandlePlataformColl(CCollider&, CPhysics&, CCollider&) const noexcept;
    CollisionType analyzeCollision(Entity&,CCollider const&, Entity&, CCollider const&) const;
    void update(LevelManager&)  const noexcept;
};