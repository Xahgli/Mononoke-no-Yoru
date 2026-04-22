#pragma once
#include <game/types.hpp>

struct DebuffSystem
{
    // Firma del sistema
    using SCMPS = MP::TypeList<CPhysics,CState>;
    using STAGS = MP::TypeList<>;

    void init(LevelManager&) const noexcept;
    void update(LevelManager&, float) const noexcept;
};

