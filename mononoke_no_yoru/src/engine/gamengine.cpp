#include "gamengine.h"
#include <game/scene/menu.h>
#include <game/scene/game.h>
#include <game/scene/pause.h>
#include <game/scene/final.h>

using Key = Renderer::KeyboardKey;
using Mouse = Renderer::MouseButton;

GameEngine::GameEngine() {
    //INICIALIZACION FACHADA
    //MG = OpenGLFacade::getInstance();

    // Iniciar el motor grafico y la ventana
    //MG->initGame(WINDOW_W, WINDOW_H, WINDOW_NAME);
    FM.getFacade()->initGame(WINDOW_W, WINDOW_H, WINDOW_NAME);  

    EventManager::setGlobalEventManager(&eventManGlobal);

    eventManGlobal.subscribe<ExitGameEvent>([this](ExitGameEvent const&) {   
        play = false;
    });

    eventManGlobal.subscribe<ChangeSceneEvent>([this](ChangeSceneEvent const& event) {

        switch (event.index)
        {
            case 0:
                SM.changeScene<Loading>(FM);
                SM.update(inputs);
                SM.changeScene<Menu>(FM);
                break;
            case 1:
                SM.changeScene<Loading>(FM);
                SM.update(inputs);
                SM.changeScene<Game>(FM);
                
                break;
            case 2:
                SM.emplece_back<Pause>(FM);
                break;
            case 3:
                SM.changeScene<Loading>(FM);
                SM.update(inputs);
                SM.changeScene<Town>(FM);
                break;
            case 4:
                SM.changeScene<Loading>(FM);
                SM.update(inputs);
                SM.changeScene<Final>(FM);
                break;
            case 7:
                SM.pop_back();
                break;

        }
    });

    SM.init(FM);


}

GameEngine::~GameEngine() { FM.getFacade()->closeGame(); }


// Recoger los inputs en la pila correspondiente
bool GameEngine::updateInputs() {
    if (FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_A)))             inputs.push(InputType::KeyDown_A);
    if (FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_B)))             inputs.push(InputType::KeyDown_B);
    if (FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_D)))             inputs.push(InputType::KeyDown_D);
    if (FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_E)))             inputs.push(InputType::KeyDown_E);
    if (FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_F)))             inputs.push(InputType::KeyDown_F);
    if (FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_K)))             inputs.push(InputType::KeyDown_K);
    if (FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_L)))             inputs.push(InputType::KeyDown_L);
    if (FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_P)))             inputs.push(InputType::KeyDown_P);
    if (FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_Q)))             inputs.push(InputType::KeyDown_Q);
    if (FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_R)))             inputs.push(InputType::KeyDown_R);
    if (FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_S)))             inputs.push(InputType::KeyDown_S);
    if (FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_W)))             inputs.push(InputType::KeyDown_W);
    if (FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_SPACE)))         inputs.push(InputType::KeyDown_SPACE);
    if (FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_ENTER)))         inputs.push(InputType::KeyDown_Enter);
    if (FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_LEFT_SHIFT)))    inputs.push(InputType::KeyDown_LEFT_SHIFT);
    if (FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_LEFT_SHIFT)) 
        && FM.getFacade()->isKeyPressed(static_cast<int>(Key::KEY_D)))          inputs.push(InputType::KeyDown_LEFT_SHIFT_AND_D);

    if (FM.getFacade()->isKeyReleased(static_cast<int>(Key::KEY_ESCAPE)))       inputs.push(InputType::KeyReleased_ESC);
    if (FM.getFacade()->isKeyReleased(static_cast<int>(Key::KEY_A)))       inputs.push(InputType::KeyReleased_A);
    if (FM.getFacade()->isKeyReleased(static_cast<int>(Key::KEY_D)))       inputs.push(InputType::KeyReleased_D);
    if (FM.getFacade()->isKeyReleased(static_cast<int>(Key::KEY_E)))       inputs.push(InputType::KeyReleased_E);
    if (FM.getFacade()->isKeyReleased(static_cast<int>(Key::KEY_I)))       inputs.push(InputType::KeyReleased_I);
    if (FM.getFacade()->isKeyReleased(static_cast<int>(Key::KEY_F)))       inputs.push(InputType::KeyReleased_F);
    if (FM.getFacade()->isKeyReleased(static_cast<int>(Key::KEY_R)))       inputs.push(InputType::KeyReleased_R);
    if (FM.getFacade()->isKeyReleased(static_cast<int>(Key::KEY_W)))       inputs.push(InputType::KeyReleased_W);
    if (FM.getFacade()->isKeyReleased(static_cast<int>(Key::KEY_S)))       inputs.push(InputType::KeyReleased_S);
    if (FM.getFacade()->isKeyReleased(static_cast<int>(Key::KEY_LEFT_CONTROL)))       inputs.push(InputType::KeyReleased_BLCK_MAYUS);
    if (FM.getFacade()->isKeyReleased(static_cast<int>(Key::KEY_LEFT_ALT)))    inputs.push(InputType::KeyReleased_ALT);
    if (FM.getFacade()->isKeyReleased(static_cast<int>(Key::KEY_ENTER)))    inputs.push(InputType::KeyReleased_ENTER);

    if (FM.getFacade()->isMButtonPressed(static_cast<int>(Mouse::MOUSE_BUTTON_LEFT)))      inputs.push(InputType::MouseDown_LEFT);
    if (FM.getFacade()->isMButtonPressed(static_cast<int>(Mouse::MOUSE_BUTTON_RIGHT)))     inputs.push(InputType::MouseDown_RIGHT);
    if (FM.getFacade()->isMButtonReleased(static_cast<int>(Mouse::MOUSE_BUTTON_LEFT)))     inputs.push(InputType::MouseReleased_LEFT);
    if (FM.getFacade()->isMButtonReleased(static_cast<int>(Mouse::MOUSE_BUTTON_RIGHT)))    inputs.push(InputType::MouseReleased_RIGHT);

    return FM.getFacade()->isKeyReleased(static_cast<int>(Key::KEY_Z));

}

void GameEngine::run() {
    //bool changeFacade = false;
    // Bucle principal del juego
    while (play)
    {   
        // Actualizar los inputs
        updateInputs();
        // Actualizar la escena
        SM.update(inputs);
        
        eventManGlobal.processGlobalEvents();     

        // if(changeFacade){
        //     !changeFacade;
        //     FM.switchFacade();
        // }
    }
}