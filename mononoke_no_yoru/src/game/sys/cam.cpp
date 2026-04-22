#include "cam.h"

void CamSystem::update(LevelManager& LM, float delta) const noexcept{

   
    auto& c = LM.getSinglentonCMP<CCam>();

    auto target = LM.getEntityById(c.targetID);
    if (!target) {
        c.targetID = LM.getEntityByTag<TPlayer>().getID();
        target = LM.getEntityById(c.targetID);
    }
    
    
    auto const& ph = LM.getComponent<CPhysics>(*target);

    float smoothFactor = 1.0f - exp(-3.0f * delta ); // Ajuste más natural
    float quickerFactor = 1.0f - exp(-6.0f * delta ); 

    float zoomTarget = c.goingUp ? c.minZ : c.maxZ;

    c.zoom += (zoomTarget - c.zoom) * quickerFactor;
        
    vec3D<float> pos = vec3D{ph.position.x(), ph.position.y()+ c.height, ph.position.z() + c.zoom};
    // Interpolación en la posición
    c.position.x() += (pos.x() - c.position.x()) * smoothFactor;
    c.position.y() += (pos.y() - c.position.y()) * smoothFactor;
    c.position.z() += (pos.z() - c.position.z()) * smoothFactor;

    // Interpolar el target de la cara
    c.target.x() += (ph.position.x() - c.target.x()) * smoothFactor;
    c.target.y() += (ph.position.y() - c.target.y()) * smoothFactor;
    c.target.z() += (ph.position.z() - c.target.z()) * smoothFactor;
    
    c.goingUp = false;
}