#pragma once
#include <cassert>
#include <deque>
#include <memory>
#include <game/scene/game.h>
#include <game/scene/menu.h>
#include <game/scene/town.h>
#include <game/scene/loading.h>


struct SceneManager {
    void init(FacadeMan& FM) {
        scenes.emplace_front(std::make_unique<Menu>(FM));
    }

    // Cambiar a la escena pasada por parametro
    template<typename Scene_t, typename... _Args>
    void changeScene(FacadeMan& FM, _Args&&... _args) {

        // Eliminamos la escena actual
        scenes.pop_front();

        // Agregamos la nueva
        scenes.emplace_front(std::make_unique<Scene_t>(FM, std::forward<_Args>(_args)...));
    }

    // Cambiar a la escena pasada por parametro
    template<typename Scene_t, typename... _Args>
    void emplece_back(_Args&&... _args) { scenes.emplace_back(std::make_unique<Scene_t>(std::forward<_Args>(_args)...)); }

    void pop_back() { scenes.pop_back(); }

    void update(std::stack<InputType>& inputs) { 
        scenes.back().get()->update(inputs);
    }


private:
    std::deque<std::unique_ptr<Scene>> scenes;


};