#include "render.h"
#include <engine/render/raylibFacade.h>


MRenderSystem::MRenderSystem(){
}

MRenderSystem::~MRenderSystem(){
    // TODO: revisar esto
    // RaylibFacade::getInstance()->unloadTexture(logo);
}

void MRenderSystem::drawControls(FacadeMan& FM) noexcept {
    FM.getFacade()->drawTexture(displa_controls, 0,0, 255, 255, 255, 255);

}

void MRenderSystem::drawMainMenu(FacadeMan& FM, int option) noexcept{
    ModelInfo mod;
    
    FM.getFacade()->drawTexture(fondo, 0,0, 255, 255, 255, 255);
    // ------------------------------------------------------------------------------
    auto game = option == 0 ? new_game.first : new_game.second;
    FM.getFacade()->drawTexture(game, 0,0, 255, 255, 255, 255);
    // ------------------------------------------------------------------------------
    auto opt = option == 1 ? options.first : options.second;
    FM.getFacade()->drawTexture(opt, 0,0, 255, 255, 255, 255);
    // ------------------------------------------------------------------------------
    auto cont = option == 2 ? controls.first : controls.second;
    FM.getFacade()->drawTexture(cont, 0,0, 255, 255, 255, 255);
    // ------------------------------------------------------------------------------
    auto ex = option == 3 ? exit.first : exit.second;
    FM.getFacade()->drawTexture(ex, 0,0, 255, 255, 255, 255);

}

void MRenderSystem::init(FacadeMan & FM)
{
    FM.getFacade()->initShaders();

    fondo = FM.getFacade()->loadTexture("assets/menu/fondo.png");
    displa_controls = FM.getFacade()->loadTexture("assets/menu/controles_display.png");
    // ------------------------------------------------------------------------------
    new_game.first = FM.getFacade()->loadTexture("assets/menu/nuevojuego.png");
    new_game.second = FM.getFacade()->loadTexture("assets/menu/nuevojuego_sel.png"); 
    // ------------------------------------------------------------------------------
    options.first = FM.getFacade()->loadTexture("assets/menu/opciones.png"); 
    options.second = FM.getFacade()->loadTexture("assets/menu/opciones_sel.png");
    // ------------------------------------------------------------------------------
    controls.first = FM.getFacade()->loadTexture("assets/menu/controles.png");
    controls.second = FM.getFacade()->loadTexture("assets/menu/controles_sel.png");
    // ------------------------------------------------------------------------------
    exit.first = FM.getFacade()->loadTexture("assets/menu/salir.png");
    exit.second = FM.getFacade()->loadTexture("assets/menu/salir_sel.png");
}

void MRenderSystem::update(int& option, FacadeMan& FM, MenuTypes current_menu) noexcept {

    FM.getFacade()->initFrame();

    FM.getFacade()->go2D();

    switch (current_menu)
    {
    case MenuTypes::MainMenu :
        drawMainMenu(FM,option);
        break;
    case MenuTypes::Controls :
        drawControls(FM);
        break;
    case MenuTypes::Loading :
        drawMainMenu(FM,option);
        break;
    
    default:
        break;
    }

    FM.getFacade()->drawAll();
    FM.getFacade()->endFrame();

}

