#include "render.h"
#include <engine/render/raylibFacade.h>


PRenderSystem::PRenderSystem(){
}

PRenderSystem::~PRenderSystem(){
    // TODO: revisar esto
    // RaylibFacade::getInstance()->unloadTexture(logo);
}


void PRenderSystem::init(FacadeMan & FM)
{
    FM.getFacade()->initShaders();

    fondo = FM.getFacade()->loadTexture("assets/menu/fondo.png");
    // ------------------------------------------------------------------------------
    resume.first = FM.getFacade()->loadTexture("assets/menu/resume_sel.png");
    resume.second = FM.getFacade()->loadTexture("assets/menu/resume.png"); 
    // ------------------------------------------------------------------------------
    exit.first = FM.getFacade()->loadTexture("assets/menu/exit_sel.png");
    exit.second = FM.getFacade()->loadTexture("assets/menu/exit.png");
}

void PRenderSystem::update(int& option, FacadeMan& FM) noexcept {

    FM.getFacade()->initFrame();

    FM.getFacade()->go2D();

    FM.getFacade()->drawTexture(fondo, 0,0, 255, 255, 255, 255);
    // ------------------------------------------------------------------------------
    auto game = option == 0 ? resume.first : resume.second;
    FM.getFacade()->drawTexture(game, 0,0, 255, 255, 255, 255);
    // ------------------------------------------------------------------------------
    auto ex = option == 1 ? exit.first : exit.second;
    FM.getFacade()->drawTexture(ex, 0,0, 255, 255, 255, 255);
    FM.getFacade()->drawAll();
    FM.getFacade()->endFrame();

}

