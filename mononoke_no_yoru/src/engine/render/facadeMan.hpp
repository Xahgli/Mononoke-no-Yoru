#pragma once

#include <memory>

#include "renderer.hpp"
#include "raylibFacade.h"
#include "openglFacade.h"

struct FacadeMan{
    private:
    std::unique_ptr<Renderer> facade;  
    RaylibFacade raylibFacade;             
    OpenGLFacade openglFacade;             
    bool usingRaylib = true;           

    
public:
    FacadeMan() {
        facade = std::make_unique<OpenGLFacade>(); 
    }

    void switchFacade() {
        if (usingRaylib) {
            facade = std::make_unique<OpenGLFacade>();
        } else {
            facade = std::make_unique<RaylibFacade>();
        }
        usingRaylib = !usingRaylib;
    }

    Renderer* getFacade() {
        return facade.get();
    }

    std::string getModelPath(std::string p) const {
        if(p != ""){ return std::string("./assets/objects/models/").append(p).append(".obj"); }
        else{ return ""; }
    }

    std::string getTextPath(std::string p) const {
        if(p != "") { return std::string("./assets/objects/textures/").append(p).append(".png"); }
        else{ return ""; }
    }
};