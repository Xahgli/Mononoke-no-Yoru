#pragma once
#include "../types.hpp"

struct CooldownSystem {
    using SCMPS = MP::TypeList<CCooldown>;
    using STAGS = MP::TypeList<>;

    void update(LevelManager&, float);
};
