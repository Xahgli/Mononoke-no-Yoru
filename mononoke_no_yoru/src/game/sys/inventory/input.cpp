#include "input.h"
#include <engine/render/facadeMan.hpp>

void clearInput2(std::stack<InputType>& inputs) {
    while ( !inputs.empty() ) 
        inputs.pop();
}

void PInputSystem::changeOption(int dir) {
    if (dir == 1) {
        selOption = (selOption + 1) % 2;
    } else {
        selOption = (selOption + 1) % 2;
    }
}



void PInputSystem::update(std::stack<InputType>& inputs,LevelManager& LM) noexcept {


    while ( !inputs.empty() ) {
        InputType& input = inputs.top();

        //std::cout << static_cast<int>(input) << std::endl;
        
        if ( input == InputType::KeyReleased_ESC)  LM.emit(ChangeSceneEvent{7}, EventScope::GLOBAL);
       
            if ( input == InputType::KeyDown_Enter || input == InputType::MouseReleased_LEFT ) {
                if (selOption == 0) {
                    LM.emit(ChangeSceneEvent{7}, EventScope::GLOBAL);
                    clearInput2(inputs);
                    return;
                }
                else if (selOption == 1) {
                    LM.emit(ChangeSceneEvent{7}, EventScope::GLOBAL);
                    LM.emit(ChangeSceneEvent{0}, EventScope::GLOBAL);
                    clearInput2(inputs);
                    return;
                }
                
            }

            
            if ( input == InputType::KeyReleased_A ) {
                changeOption(1);
            }
            
            if( input == InputType::KeyReleased_D ) {
                changeOption(2);
            }
            
        



        inputs.pop();
    }
}

int PInputSystem::getOption() { return selOption; }