#include "soundGame.h"

void SoundSystemGame::init(LevelManager& LM, ISound* is) {

    soundEngine = is;
    loadedSounds.reserve(32);
    loadedInstances.reserve(128);

    is->loadBank("Master");
    is->loadBank("Master.strings");

    auto& player = LM.getEntityByTag<TPlayer>();
    auto& cs = LM.getComponent<CSound>(player);

    LM.suscribirse<PlayerJumpEvent>([&cs](const PlayerJumpEvent&) {
        cs.getSoundData("Jugador/salto").shouldPlay = true;
    }); 
    LM.suscribirse<PlayerMoveEventSound>([&cs](const PlayerMoveEventSound& event) {
        if((event.moveX != 0.0f || event.moveY != 0.0f) && event.vL == 0){
            cs.getSoundData("Jugador/pasos").shouldPlay = true;
        } else {
            cs.getSoundData("Jugador/pasos").shouldPlay = false;
            cs.getSoundData("Jugador/pasos").playbackState = false;
            cs.getSoundData("Jugador/pasos").shouldStop = true;
        }

    });
  
    LM.suscribirse<EnemyStateSound>([&LM,&cs,this](const EnemyStateSound& event) {

        std::string name = "Enemigo/enemigoVoz";

        auto en   = LM.getEntityById(event.id1);

        if(en->get().hasTag<TEnemy>()){

            auto sc   = LM.getComponent<CSound>(*en);  
            auto scid = sc.getUUID();
            auto sdid = sc.getSoundData(name).id;
            soundEngine->switchState(scid, sdid, name, event.state);

        }

        std::string wname = "Musica/musica";
        auto world = LM.getEntityByTag<TWorld>();
        auto wsc = LM.getComponent<CSound>(world);
        auto wscid = wsc.getSoundData(wname).componentID;
        auto wsdid = wsc.getSoundData(wname).id;

        soundEngine->switchState(wscid, wsdid, wname, event.state);


        /*
        
        Obtener la entidad
        Obtener el sonido desde loadedInstances 
        Comprobar si es true (esta en combate) o false (no esta en combate)
        Llamar a switchEnemyState

        
        */

    });

    LM.suscribirse<PlayerAttackEvent>([&cs](const PlayerAttackEvent&) {
        cs.getSoundData("Jugador/ataqueBasico").shouldPlay = true;    
    });

    LM.suscribirse<PlayerShieldEvent>([&cs](const PlayerShieldEvent&) {
        cs.getSoundData("Jugador/escudo").shouldPlay = true;    
    });

    LM.suscribirse<PlayerDashEvent>([&cs](const PlayerDashEvent&) {
        cs.getSoundData("Jugador/dash").shouldPlay = true;    
    });

    LM.suscribirse<PlayerChargedEvent>([&cs, this](const PlayerChargedEvent& ) {
        if(!soundEngine->getPlaybackState(cs.getUUID(), cs.getSoundData("Jugador/ataqueCargado").id, "Jugador/ataqueCargado")){
            //std::cout << "OJO QUE CARGO" << std::endl;
            cs.getSoundData("Jugador/ataqueCargado").shouldPlay = true;
        }
    });
    LM.suscribirse<PlayerReleaseEvent>([&cs, this](const PlayerReleaseEvent& ) {
        soundEngine->switchState(cs.getUUID(), cs.getSoundData("Jugador/ataqueCargado").id, "Jugador/ataqueCargado", 1);
    });

    LM.suscribirse<EntityDeath>([&LM, this](const EntityDeath& event) {
        auto entidad = LM.getEntityById(event.id1);
        if (entidad.has_value() && entidad->get().hasComponent<CSound>()) {
            auto& cs = LM.getComponent<CSound>(*entidad);
            auto scid = cs.getUUID();
            if(entidad->get().hasComponent<CPerception>()){
                std::string wname = "Musica/musica";
                auto world = LM.getEntityByTag<TWorld>();
                auto wsc = LM.getComponent<CSound>(world);
                auto wscid = wsc.getSoundData(wname).componentID;
                auto wsdid = wsc.getSoundData(wname).id;

                soundEngine->switchState(wscid, wsdid, wname, 0);
            }
            deleteFromLS(scid);
        }
    });


    LM.suscribirse<ColisionEvent>([&LM,&cs](const ColisionEvent& evento) {
        auto e1 {LM.getEntityById(evento.id1)};
        auto e2 {LM.getEntityById(evento.id2)};

        if(e1->get().hasTag<TBullet>()){
            if ( e2->get().hasTag<TPlayer>() || e2->get().hasTag<TEnemy>() ) {
                auto& soundC = LM.getComponent<CSound>(*e2);
                soundC.getSoundData("Jugador/impactoAtaques").shouldPlay = true;
            }else if ( e2->get().hasTag<TShield>() ) {
                cs.getSoundData("Jugador/recibirMagia").shouldPlay = true;
            }
        } else if(e2->get().hasTag<TBullet>()) {
            if ( e1->get().hasTag<TPlayer>() || e1->get().hasTag<TEnemy>() ) {
                auto& soundC = LM.getComponent<CSound>(*e1);
                soundC.getSoundData("Jugador/impactoAtaques").shouldPlay = true;
            }else if ( e1->get().hasTag<TShield>() ) {
                cs.getSoundData("Jugador/recibirMagia").shouldPlay = true;
            }
        }
            
    });

    LM.suscribirse<PowerUpEvent>([&LM,&cs](const PowerUpEvent& evento) {
        
        switch (evento.type)
        {
        case 0:
            cs.getSoundData("Jugador/recibirGolpe").shouldPlay = true;
            //std::cout << "CAJA REVIENTA" << std::endl;
            break;
        case 1:
            cs.getSoundData("Efectos/vida").shouldPlay = true;
            //std::cout << "VIDA" << std::endl;
            break;
        case 2:
            cs.getSoundData("Efectos/mana").shouldPlay = true;
            //std::cout << "MANA" << std::endl;
            break;
        case 3:
            cs.getSoundData("Efectos/moneda").shouldPlay = true;
            //std::cout << "MONEDA" << std::endl;
            break;
        default:
            break;
        }
            
    });

    LM.suscribirse<DoorOpen>([&LM,&cs](const DoorOpen& event) {

        auto e1 {LM.getEntityById(event.id1)};
        auto& sc = LM.getComponent<CSound>(*e1);
        sc.getSoundData("Efectos/moverPuerta").shouldPlay = true;
  
        //std::cout << "PUERTA SE ABRE" << std::endl;
            
    });

     LM.suscribirse<DoorTime>([&LM,&cs](const DoorTime& event) {

     
        //std::cout << "TIEMPO PARA CERRAR:   " << event.time << std::endl;
            
    });

    LM.suscribirse<OpenChest>([&LM,&cs](const OpenChest& event) {

        auto e1 {LM.getEntityById(event.id1)};
        auto& sc = LM.getComponent<CSound>(*e1);
        sc.getSoundData("Efectos/cerradura").shouldPlay = true;
        
        //std::cout << "ABRO COFRE" << std::endl;
            
    });

    LM.suscribirse<OpenDoor>([&LM,&cs](const OpenDoor& event) {

        auto e1 {LM.getEntityById(event.id1)};
        auto& sc = LM.getComponent<CSound>(*e1);
        sc.getSoundData("Efectos/cerradura").shouldPlay = true;
        
        //std::cout << "ABRO PUERTA" << std::endl;
            
    });

    LM.suscribirse<DoorSwitch>([&LM,&cs](const DoorSwitch& ) {
        
        cs.getSoundData("Jugador/impactoAtaques").shouldPlay = true;
        //std::cout << "IMPACTO EN EL SWITCH" << std::endl;
            
    });


 }

void SoundSystemGame::update(LevelManager& LM) {
    // Actualizar posicion del Listener
    updateListener(LM);

    //std::cout << "Sonidos cargados: " << loadedSounds.size() << std::endl;
    //std::cout << "Instancias cargadas: " << loadedInstances.size() << std::endl;

    // Actualizar VCAs
    auto vca = LM.getSinglentonCMP<CVca>();
    for (const auto& [name, valuePtr] : vca.vcas) {
        soundEngine->setVCAVolume(name, *valuePtr);
    }

    // Iterar sobre todas las entidades con un CSound
    LM.foreach<SYSCMPs, SYSTAGs>([&](Entity& e, CSound& soundComponent) {

        //std::cout << "Entidad en update: " << e.getID() << std::endl;

        auto scid = soundComponent.getUUID();

        // Iterar hasta el número de sonidos almacenados (soundCount)
        for (std::size_t i = 0; i < soundComponent.soundCount; ++i) {
            auto& soundData = soundComponent.sounds[i];
            int sdid = soundData.id;

                    // Actualizar posicion para sonidos 3D
            if(soundEngine->is3D("event:/" + soundData.name) && e.hasComponent<CPhysics>()){
                auto& physics = LM.getComponent<CPhysics>(e);
                soundEngine->set3DAttributes(
                    scid, sdid,
                    physics.position,
                    physics.velocitys,
                    calculateForwardVector(physics.orientation),
                    soundData.name);
            }


            //std::cout << "Intentando cargar el sonido: " << e.getID() << " " << scid << " " << sdid << " " << soundData.name << " " << soundData.shouldPlay << " " << soundData.playbackState << " " << soundData.shouldStop << " " << soundData.shouldDelete << std::endl;
            
            loadSound(e.getID(), scid, sdid, soundData);

            if(soundData.shouldPlay){
                soundData.shouldPlay = false;
            }
            if(soundData.shouldStop){
                soundData.shouldStop = false;
            }

        }

    });

    for (auto it = loadedInstances.begin(); it != loadedInstances.end();) {

        sound& s = *it;

        if(s.sd.shouldPlay && !s.sd.playbackState && !s.sd.shouldStop){
            //std::cout << "Reproduciendo sonido: " << s.scid << " " << s.sd.id << " " << s.sd.name << std::endl;
            soundEngine->playEvent(s.scid, s.sd.id, s.sd.name);
            s.sd.shouldPlay = false;
            s.sd.playbackState = true;
        } else if(!s.sd.shouldPlay && !s.sd.playbackState && s.sd.shouldStop){
            soundEngine->stopEvent(s.scid, s.sd.id, s.sd.name);
            s.sd.shouldStop = false;
            s.sd.playbackState = false;
        }

        if (s.sd.shouldDelete) {
            soundEngine->deleteEventInstance(s.scid, s.sd.id, s.sd.name);
            it = loadedInstances.erase(it);  
        } else {
            ++it; 
        }

    }
        
}

void SoundSystemGame::updateLoadInstances(const int scid, const int sdid, SoundData& sd, SoundData& nsd) {
    
    sd.playbackState = nsd.playbackState;
    sd.shouldPlay = nsd.shouldPlay;
    sd.shouldStop = nsd.shouldStop;

    if(sd.shouldPlay && !sd.playbackState && !sd.shouldStop){
        return;
    }
    
    if(sd.playbackState && sd.shouldPlay){
        sd.shouldPlay = false;
    }

    auto pb = soundEngine->getPlaybackState(scid, sdid, sd.name);

    if(pb == 0){
        sd.playbackState = true;
    } 
    if(pb == 2){
        sd.playbackState = false;
        sd.shouldStop = true;
    }

    //std::cout << "PBS:                                     " << pb << std::endl;
    //std::cout << "PLAYBACKSTATE                            " << sd.playbackState << std::endl;

}


void SoundSystemGame::deleteFromLS(const size_t scidToDelete) {
    // Itera usando un iterador para poder borrar elementos durante el recorrido
    for (auto it = loadedInstances.begin(); it != loadedInstances.end(); ) {
        // Si el scid de la instancia coincide con el scid que queremos borrar...
        if (it->scid == scidToDelete) {
            soundEngine->deleteEventInstance(it->scid, it->sd.id, it->sd.name);
            it = loadedInstances.erase(it);
        } else {
            ++it;
        }
    }
}




void SoundSystemGame::loadSound(const std::size_t eid, const uint64_t scid, const int sdid, SoundData& sd) {

    // Verificar si el sonido ya está en loadedSounds
    auto soundIt = std::find_if(loadedSounds.begin(), loadedSounds.end(),
        [&sd](const std::string& s) {
            return s == sd.name;
        });

    if (soundIt == loadedSounds.end()) {
        // El sonido no está en loadedSounds
        if (loadedSounds.size() >= 32) {  // Verificar límite de capacidad
            std::cerr << "Error: Límite de sonidos alcanzado (32)." << std::endl;
            return;
        }

        // Añadir el sonido a loadedSounds
        //std::cout << "Creada la descripcion del sonido: " << eid << " " << scid << " " << sdid << " " << sd.name << std::endl;
        loadedSounds.push_back({sd.name});

      
    } 
    // Verificar si la instancia ya está en loadedInstances
    auto instanceIt = std::find_if(loadedInstances.begin(), loadedInstances.end(),
        [&eid, &scid, &sd](const sound& ss) {
            return ss.eid == eid && ss.scid == scid && ss.sd.name == sd.name;
        });

    if (instanceIt == loadedInstances.end()) {
        // La instancia no está en loadedInstances
        if (loadedInstances.size() >= 128) {  // Verificar límite de capacidad
            std::cerr << "Error: Límite de instancias alcanzado (128)." << std::endl;
            return;
        }
        //std::cout << "HA LLEGADO " << std::endl;
        //std::cout << "Creada la instancia del sonido: " << eid << " " << scid << " " << sdid << " " << sd.name << std::endl;
        loadedInstances.emplace_back(eid, scid, sd);
    } else {
        // La instancia ya está en loadedInstances
        updateLoadInstances(scid, sdid, instanceIt->sd, sd);
        
    }

    soundEngine->loadEvent(scid, sdid, sd.name, "event:/" + sd.name);

}


void SoundSystemGame::updateListener(LevelManager& LM) {
    auto& listener = LM.getEntityByTag<TPlayer>();
    auto& physics = LM.getComponent<CPhysics>(listener);
    auto& LComp = LM.getSinglentonCMP<CListener>();

    LComp.updateAttributes(
        physics.position,
        physics.velocitys,
        calculateForwardVector(physics.orientation)
    );

    soundEngine->setListener(LComp);
}


vec3D<float> SoundSystemGame::calculateForwardVector(float orientation) {
    
    if (orientation >= -0.25f * std::numbers::pi && orientation <= 0.25f * std::numbers::pi) {
        return {1.0f, 0.0f, 0.0f};  
    } else if (orientation >= 0.75f * std::numbers::pi || orientation <= -0.75f * std::numbers::pi) {
        return {-1.0f, 0.0f, 0.0f}; 
    } else if (orientation >= 0.25f * std::numbers::pi && orientation <= 0.75f * std::numbers::pi) {
        return {0.0f, 0.0f, 1.0f};  
    } else {
        return {0.0f, 0.0f, -1.0f}; 
    }
    
}
