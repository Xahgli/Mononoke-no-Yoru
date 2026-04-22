#pragma once
#include "scene.h"
#include <engine/inputypes.h>
#include <game/types.hpp>
#include <game/sys/menu/input.h>
#include <game/sys/menu/render.h>
#include <game/sys/menu/colision.h>
#include <game/sys/soundMenu.h>


class Menu : public Scene {

public:
    Menu(FacadeMan&);
    ~Menu();
    void update(std::stack<InputType>&) override;

private:

    //Sistemas
    MInputSystem    inpSys{};
    MRenderSystem   rendSys{};
    SoundSystemMenu soundSys;
    MColisionSystem colSys{};
    //--------------------------
    LevelManager    LM{};
    ISound*         isound;

};