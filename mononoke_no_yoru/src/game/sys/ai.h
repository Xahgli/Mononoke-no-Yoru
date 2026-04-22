#pragma once
#include "../types.hpp"
#include <engine/aiman.hpp>

struct AISystem {
    using SYSCMPs = MP::TypeList<AIComponent, CPhysics, CPerception, CCooldown>;
    using SYSTAGs = MP::TypeList<TEnemy>;

    void update(LevelManager& EM,AIManager&, float const) const noexcept;

};