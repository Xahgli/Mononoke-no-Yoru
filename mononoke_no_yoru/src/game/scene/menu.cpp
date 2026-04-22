#include "menu.h"

Menu::Menu(FacadeMan & FM) : Scene(FM)
{
    isound = &FmodSoundEngine::getInstance();
    isound->initialize();
    isound->loadBank("menus");

    rendSys.init(FM);

    auto& menu = LM.createEntity();
    LM.addTag<TMenu>(menu);
    auto& cs = LM.addComponent<CSound>(menu);
    cs.addSound("Menus/menuAbrir");
    cs.addSound("Menus/menuCancelar");
    cs.addSound("Menus/menuCerrar");
    cs.addSound("Menus/menuConfirmacion");
    cs.addSound("Menus/menuError");
    cs.addSound("Menus/menuHover");
    cs.addSound("Menus/menuNavegar");
    cs.addSound("Menus/menuNotificacion");
    cs.addSound("Menus/menuSeleccion");
    cs.addSound("Menus/menuTransicion");
    cs.addSound("Menus/menuEntrar");
    cs.addSound("Menus/menuComenzar");
    cs.addSound("Menus/menuNavegar2");
    cs.addSound("Menus/menuMusica");
    cs.getSoundData("Menus/menuEntrar").shouldPlay = true;
    cs.getSoundData("Menus/menuMusica").shouldPlay = true;

    soundSys.init(LM,isound,menu.getID());

    constexpr float w = 150;
    constexpr float h = 350;
    constexpr float sangia = 190;
    auto wsizes = FM.getFacade()->getScreenSizes();

    auto x = wsizes.first/2 - w/2+ 90;
    auto y = wsizes.second/2 - h/2;

    for ( std::size_t i=0; i < 4; ++i)  {
        auto& e = LM.createEntity();
        LM.addComponent<CCollider>(e,CCollider{
            .type = CCollider::Type::AABB,
            .worldPosition = vec3D<float>{x+ i*sangia,y,0},
            .size = vec3D<float>{w,h,0},
        });
        
    }

}

// Destructor
Menu::~Menu() { 
    FM.getFacade()->freeResources();
    isound->shutdown();
}


void Menu::update(std::stack<InputType> &inputs)
{
    colSys.update(LM,FM,inpSys.selOption, inpSys.currentMenu);
    rendSys.update(inpSys.selOption, FM, inpSys.currentMenu);
    isound->update();
    soundSys.update(LM);
    inpSys.update(inputs,LM,FM.getFacade()->getFrameTime(), FM);
    LM.update();
}