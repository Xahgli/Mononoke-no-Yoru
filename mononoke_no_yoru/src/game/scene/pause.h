#pragma once
#include "scene.h"
#include <engine/inputypes.h>
#include <game/types.hpp>
#include <game/sys/inventory/input.h>
#include <game/sys/inventory/render.h>
#include <game/sys/inventory/colision.h>


class Pause : public Scene {

public:
    Pause(FacadeMan&);
    ~Pause();
    void update(std::stack<InputType>&) override;

private:

    //Sistemas
    PInputSystem    inpSys{};
    PRenderSystem   rendSys{};
    PColisionSystem colSys{};
    //--------------------------
    LevelManager    LM{};

};