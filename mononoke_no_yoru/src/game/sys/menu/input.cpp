#include "input.h"
#include <engine/render/facadeMan.hpp>

void clearInput(std::stack<InputType>& inputs) {
    while ( !inputs.empty() ) 
        inputs.pop();
}

void MInputSystem::changeOption(int dir) {
    if(dir == 1){
        selOption = (selOption + 3) % 4;
    }
    else{
        selOption = (selOption + 1) % 4;
    }
}

void MInputSystem::doTransition(LevelManager& LM, float delta) {
    transitionTime += delta;
    
    if ( transitionTime >= transitionTimeMax ) {
        LM.emit(ChangeSceneEvent{3}, EventScope::GLOBAL);
        
    }
}

void MInputSystem::update(std::stack<InputType>& inputs,LevelManager& LM, float delata, FacadeMan& FM) noexcept {
    if ( transition ) {
        clearInput(inputs);
        doTransition(LM, delata);
        return;
    }


    while ( !inputs.empty() ) {
        InputType& input = inputs.top();

        //std::cout << static_cast<int>(input) << std::endl;
        
        if ( input == InputType::KeyReleased_ESC) {
            if ( currentMenu == MenuTypes::MainMenu ) LM.emit(ExitGameEvent{}, EventScope::GLOBAL);
            else currentMenu = MenuTypes::MainMenu;
            
        }
        if ( currentMenu == MenuTypes::MainMenu ) {
            
            if ( input == InputType::KeyDown_Enter || input == InputType::MouseDown_LEFT ) {
                LM.emit(MenuEvent{InputType::KeyDown_Enter,selOption});
                if( selOption == 0 ) {
                    transition = true;
                    currentMenu = MenuTypes::Loading;
                }else if (selOption == 3)  LM.emit(ExitGameEvent{}, EventScope::GLOBAL);
                
            }
            if ( input == InputType::KeyReleased_ENTER || input == InputType::MouseReleased_LEFT){
                LM.emit(MenuEvent{InputType::KeyReleased_ENTER,selOption});
                if ( selOption == 1) FM.getFacade()->ToggleFullScreen();
                
                if ( selOption == 2) currentMenu = MenuTypes::Controls;
            } 
            
            if ( input == InputType::KeyReleased_A ) {
                LM.emit(MenuEvent{input,selOption});
                changeOption(1);
            }
            
            if( input == InputType::KeyReleased_D ) {
                LM.emit(MenuEvent{input,selOption});
                changeOption(2);
            }
            
        }


        inputs.pop();
    }
}

int MInputSystem::getOption() { return selOption; }