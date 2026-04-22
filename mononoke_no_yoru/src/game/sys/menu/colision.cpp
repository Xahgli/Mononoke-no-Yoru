#include "colision.h"

constexpr float w = 150;
constexpr float h = 350;
constexpr float sangia = 190;

bool isPointInsideCollider(float mX, float mY, const CCollider& collider) noexcept {
    // Verificar si el punto está dentro del AABB
    return (mX >= collider.worldPosition.x() &&
            mX <= collider.worldPosition.x() + collider.size.x() &&
            mY >= collider.worldPosition.y() &&
            mY <= collider.worldPosition.y() + collider.size.y());
}

void MColisionSystem::update(LevelManager& LM, FacadeMan& FM,int& option, MenuTypes menuState) const noexcept {
    if ( menuState != MenuTypes::MainMenu ) return;
    // Si no es el menu principal no hacemos nada
    int contador = 0;
    auto wsizes = FM.getFacade()->getScreenSizes();
    auto mX = FM.getFacade()->getMouseX();
    auto mY = FM.getFacade()->getMouseY();

    LM.foreachCMP<CCollider>([&](CCollider& cc) {
        auto x = wsizes.first/2 - w/2+ 90;
        auto y = wsizes.second/2 - h/2;
        cc.worldPosition = { x + contador*sangia, y, 0.f };
        if (isPointInsideCollider(mX, mY, cc)) {
            if ( option != contador ) LM.emit(MenuEvent{InputType::KeyReleased_A,contador});
            option = contador;
        }
            
        contador++;

    });

}