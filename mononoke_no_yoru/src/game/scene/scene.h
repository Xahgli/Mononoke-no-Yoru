#pragma once
#include <stack>
#include <engine/eventman.hpp>
#include "../../engine/render/facadeMan.hpp"
#include "../../engine/inputypes.h"

// Clase abstracta pensada para ser implementada por cada escena que creemos
class Scene {

protected:
        FacadeMan& FM;

public:
        Scene(FacadeMan& fm) : FM(fm) {};
        virtual ~Scene() = default;  // Destructor virtual
        virtual void update(std::stack<InputType>&) = 0;
};