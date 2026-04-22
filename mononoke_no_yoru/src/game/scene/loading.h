#pragma once
#include "scene.h"
#include <engine/inputypes.h>
#include <game/types.hpp>
#include <game/sys/inventory/lrender.h>



class Loading : public Scene {

public:
    Loading(FacadeMan&);
    ~Loading();
    void update(std::stack<InputType>&) override;

private:

    //Sistemas
    LRenderSystem rendSys{};
    //--------------------------
    LevelManager    LM{};

};