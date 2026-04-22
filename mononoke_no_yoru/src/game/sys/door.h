#pragma once

#include "../types.hpp"

struct DoorSystem{
    using SCMPs = MP::TypeList<CDoor>;
    using STAGs = MP::TypeList<TDoor>;

    void update(LevelManager&);
};