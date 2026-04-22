#pragma once
#include "../types.hpp"
#include "../../engine/fabric.hpp"

struct AIBasicSystem {
    using SCMPs = MP::TypeList<CPhysics, CPerception,CCooldown, CState>;
    using STAGs = MP::TypeList<TGenericEnemy>;
    void update(LevelManager&,Fabrica&) const noexcept;

private:

    const float vel{ 5 };
};  