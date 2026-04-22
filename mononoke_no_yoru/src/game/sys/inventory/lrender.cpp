#include "lrender.h"
#include <engine/render/raylibFacade.h>


LRenderSystem::LRenderSystem(){
}

LRenderSystem::~LRenderSystem(){

}



void LRenderSystem::init(FacadeMan & FM)
{
    FM.getFacade()->initShaders();

    fondo = FM.getFacade()->loadTexture("assets/menu/loading.png");

}

void LRenderSystem::update(FacadeMan& FM) noexcept {

    FM.getFacade()->initFrame();

    FM.getFacade()->go2D();

    FM.getFacade()->drawTexture(fondo, 0,0, 255, 255, 255, 255);
    

    FM.getFacade()->drawAll();
    FM.getFacade()->endFrame();

}

