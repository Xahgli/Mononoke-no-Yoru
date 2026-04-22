#pragma once
#include "../types.hpp"

struct PuzzleSystem{

    using SCMPs = MP::TypeList<CSwitch, CRender>;
    using STAGs = MP::TypeList<>;

    void init(LevelManager&) noexcept;
    void update(LevelManager&, float) noexcept;
};