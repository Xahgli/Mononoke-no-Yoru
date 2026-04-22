#pragma once

#include "../types.hpp"
 

struct ChestSystem{
    using SCMPs = MP::TypeList<CInventory>;
    using STAGs = MP::TypeList<>;

    void update(LevelManager&);
};