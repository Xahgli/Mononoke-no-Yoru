#pragma once
#include "../types.hpp"
#include "../../engine/fabric.hpp"

struct PowerUpSystem{

        using SCMPs = MP::TypeList<CPowerUp>;
        using STAGs = MP::TypeList<>;

        bool hit {false};

        void init(LevelManager&) noexcept;
        void spawnPowerUp(LevelManager&, Fabrica&, vec3D<float> const) noexcept;
        void update (LevelManager&, Fabrica&) noexcept;
};