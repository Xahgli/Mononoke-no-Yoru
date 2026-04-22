#include "town.h"
#include <iostream>
#include <string>
#include "../../engine/fmodse.h"
#include <engine/render/raylibFacade.h>

Town::Town(FacadeMan& FM) : Scene(FM), fabric(LM, FM) {
    // Iniciar el motor de sonido
    isound =  &FmodSoundEngine::getInstance();   
    isound->initialize();
    isound->loadBank("ambience");
    isound->loadAllBanksInDirectory("assets/bank/");
    //Iniciar las entidades  a
    initLevel();

     
    //---------------------------------------------
    // Iniciar los sistemas que lo necesiten  
    //---------------------------------------------
    phySys.init(LM); 
    debuffSys.init(LM);
    HealthSys.init(LM);
    BullSys.init(LM);
    soundSys.init(LM,isound);
    renSys.init(FM);
    puzSys.init(LM);
    powerUpSys.init(LM);
    dialSys.init(LM);
    
    LM.suscribirse<FireBulletEvent>([this](FireBulletEvent const& event) {   
        fabric.createBullet(event.pos, event.dir, event.vMax, event.dmg, event.slow, event.type); 
    });

    LM.suscribirse<FireSpyderwebEvent>([this](FireSpyderwebEvent const& event) {
        fabric.createSpiderweb(event.pos, event.dir, event.vMax, event.dmg);
    });

    LM.suscribirse<BiteEvent>([this](BiteEvent const& event) {
        fabric.createBite(event.pos, event.obb, event.w, event.h, event.l, event.dir);
    });


}

Town::~Town() {
    FM.getFacade()->freeResources();
    isound->shutdown(); 
    LM.resetEntityIDs();
}

void Town::initLevel() {
 

    fabric.loadLevel("assets/levels/Town_8.json",AIM);         
      
    //--------------------------  
    // JUGADOR
    // -------------------------  
    
    isound->loadBank("player");
    isound->loadBank("enemy"); 
    isound->loadBank("fx");

         
    //--------------------------
    // CAMARA 
    // -------------------------

    fabric.createCam();   
  
}

void Town::update(std::stack<InputType>& inputs) {
    
    bool const& activePause = LM.getSinglentonCMP<DebugBoardComponent>().pause;    
    
    
    inputSys.update(LM, FM.getFacade()->getFrameTime(), inputs);
    renSys.update(LM, FM);       
    isound->update();
    soundSys.update(LM);
       
    if (!activePause) {   

        cooldSys.update(LM, FM.getFacade()->getFrameTime());
        debuffSys.update(LM,FM.getFacade()->getFrameTime());
        percepSys.update(LM);
        AIBasSys.update(LM,fabric);
        phySys.update(LM, FM.getFacade()->getFrameTime());
        ColSys.update(LM);
        AISys.update(LM, AIM, FM.getFacade()->getFrameTime());
        MechSys.update(LM, fabric, FM.getFacade()->getFrameTime(),FM);  
        BullSys.update(LM);
        HealthSys.update(LM);
        manaSys.update(LM, FM.getFacade()->getFrameTime());   
        lifetSys.update(LM, FM.getFacade()->getFrameTime());
        puzSys.update(LM, FM.getFacade()->getFrameTime());
        dialSys.update(LM, FM.getFacade()->getFrameTime());
        doorSys.update(LM);
        chestSys.update(LM);  
        camSystem.update(LM,FM.getFacade()->getFrameTime());
        powerUpSys.update(LM, fabric);
        pathSys.update(LM);   
        LM.update();
        
        
    }


    
    

}