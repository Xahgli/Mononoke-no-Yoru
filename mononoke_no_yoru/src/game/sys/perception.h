#pragma once
#include "../types.hpp"

struct PerceptionSystem{
    using SCMPs = MP::TypeList<CPhysics, CPerception, AIComponent>;
    using STAGs = MP::TypeList<>;

    void update(LevelManager& LM) const noexcept;
};