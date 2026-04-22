#pragma once
#include "sceneman.hpp"
#include "eventman.hpp"
#include "render/facadeMan.hpp"
#include "inputypes.h"
#include <stack>
#include <queue>
// --------------------------------------------------------------------------------------------------
// Clase que gestiona las escenas del juego, actualiza los inputs recibidos y la ventana del juego
// --------------------------------------------------------------------------------------------------

class GameEngine{
public:
    GameEngine();
    ~GameEngine();
    bool updateInputs();
    void run();

private:
    FacadeMan FM{};
    std::stack<InputType> inputs;
    EventManager eventManGlobal{true};
    SceneManager SM;
    int WINDOW_W{ 1600 };
    int WINDOW_H{ 900 };
    char const* WINDOW_NAME{"Mononoke No Yoru" };
    int TARGET_FPS{ 60 };
    bool play{ true };

};