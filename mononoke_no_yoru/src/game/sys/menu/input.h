#pragma once
#include <game/types.hpp>
#include "../../../engine/render/renderer.hpp"
#include <engine/inputypes.h>
#include "menutypes.hpp"

struct FacadeMan;

struct MInputSystem {

    int selOption{0};
    MenuTypes currentMenu { MenuTypes::MainMenu };
    
    void doTransition(LevelManager&, float delta);
    void changeOption(int);
    void update(std::stack<InputType>&,LevelManager&, float, FacadeMan& FM) noexcept;

    int getOption();
    private:
        bool transition { false };
        float transitionTime { 0.f };
        float transitionTimeMax { 4.5f };
};