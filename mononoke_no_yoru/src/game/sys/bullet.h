#pragma once
#include "../types.hpp"

struct BulletSystem{

    using BSCMPs = MP::TypeList<CPhysics>;
    using BSTAGs = MP::TypeList<TBullet>;

    void init(LevelManager&) const noexcept;
    void update(LevelManager&) const noexcept;

};