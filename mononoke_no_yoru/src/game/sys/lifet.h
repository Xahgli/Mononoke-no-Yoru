#pragma once

#include "../types.hpp"

struct LifeTimeSystem {
    // Firma del sistema
    using SCMPS = MP::TypeList<CLifeTime>;
    using STAGS = MP::TypeList<>;

    void update(LevelManager&,float) const noexcept;
};