#pragma once

#include <game/types.hpp>
#include <engine/render/facadeMan.hpp>
#include "menutypes.hpp"


struct MColisionSystem {
    void update(LevelManager& LM, FacadeMan& FM,int&, MenuTypes) const noexcept;

};