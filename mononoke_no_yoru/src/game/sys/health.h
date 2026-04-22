#pragma once
#include "../types.hpp"

struct HealthSystem{

    using SCMPs = MP::TypeList<CHealth>;
    using STAGs = MP::TypeList<>;

    void init(LevelManager&) const noexcept;
    void update(LevelManager&) const noexcept;
};