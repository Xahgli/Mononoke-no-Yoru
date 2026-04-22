#pragma once
#include <game/types.hpp>
#include "../../../engine/render/renderer.hpp"
#include <engine/inputypes.h>

struct FacadeMan;

struct PInputSystem {

    int selOption{0};
    
    void changeOption(int);
    void update(std::stack<InputType>&,LevelManager&) noexcept;

    int getOption();

};