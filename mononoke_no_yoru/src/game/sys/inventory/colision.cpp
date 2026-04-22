#include "colision.h"

constexpr float w = 150;
constexpr float h = 350;
constexpr float sangia = 190;

bool isPointInsideCollider2(float mX, float mY, const CCollider& collider) noexcept {
    // Verificar si el punto está dentro del AABB
    return (mX >= collider.worldPosition.x() &&
            mX <= collider.worldPosition.x() + collider.size.x() &&
            mY >= collider.worldPosition.y() &&
            mY <= collider.worldPosition.y() + collider.size.y());
}

void PColisionSystem::update(LevelManager& LM, FacadeMan& FM,int& option) const noexcept {
    // Si no es el menu principal no hacemos nada
    int contador = 0;
    auto wsizes = FM.getFacade()->getScreenSizes();
    auto mX = FM.getFacade()->getMouseX();
    auto mY = FM.getFacade()->getMouseY();

    LM.foreachCMP<CCollider>([&](CCollider& cc) {

        if (isPointInsideCollider2(mX, mY, cc)) {
            if ( option != contador ) LM.emit(MenuEvent{InputType::KeyReleased_A,contador});
            option = contador;
        }
            
        contador++;

    });

}