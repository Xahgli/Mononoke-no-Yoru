#pragma once

#include <game/types.hpp>
#include <engine/render/facadeMan.hpp>


struct PColisionSystem {
    void update(LevelManager& LM, FacadeMan& FM,int&) const noexcept;

};