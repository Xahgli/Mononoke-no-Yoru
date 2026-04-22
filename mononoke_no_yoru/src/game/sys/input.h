#pragma once

#include "../types.hpp"
#include "../../engine/inputypes.h"
#include "../../engine/render/renderer.hpp"
#include <stack>


struct userInputSystem{
    //Firma del sistema
    using SYSCMPS = MP::TypeList<CPhysics>;
    using SYSTAGS = MP::TypeList<TPlayer>;

    void update(LevelManager&,const float,std::stack<InputType>&);


private:
    float accumulatedDt { 0 };
    bool andando        { false };
    bool want2jump      { false };
    float bufferJump    { 0.2f };
};