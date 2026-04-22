#include "pause.h"

Pause::Pause(FacadeMan& FM) : Scene(FM) {

    rendSys.init(FM);
    
    constexpr float w = 150;
    constexpr float h = 350;
    constexpr float sangia = 190;
    auto wsizes = FM.getFacade()->getScreenSizes();
    
    auto x = wsizes.first/2 - w/2+ 200;
    auto y = wsizes.second/2 - h/2;
    
    for ( std::size_t i=0; i < 2; ++i)  {
        auto& e = LM.createEntity();
        LM.addComponent<CCollider>(e,CCollider{
            .type = CCollider::Type::AABB,
            .worldPosition = vec3D<float>{x+ i*sangia,y,0},
            .size = vec3D<float>{w,h,0},
        });
        
    }
    
}

Pause::~Pause() {
}

void Pause::update(std::stack<InputType>& inputs) {

    colSys.update(LM,FM,inpSys.selOption);
    rendSys.update(inpSys.selOption, FM);
    inpSys.update(inputs,LM);

}