#pragma once
#include <game/types.hpp>

struct ManaSystem{
    using SCMPS = MP::TypeList<CMana>;
    using STAGS = MP::TypeList<>;

    void update(LevelManager&,float) const noexcept;
};
