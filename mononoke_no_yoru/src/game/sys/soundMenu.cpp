#include "soundMenu.h"
#include "input.h"

void SoundSystemMenu::init(LevelManager& LM, ISound* is, std::size_t id) {

    soundEngine = is;
    loadedSounds.reserve(32);
    loadedInstances.reserve(128);

    is->loadBank("Master");
    is->loadBank("Master.strings");

    cmpId = id;

    LM.suscribirse<MenuEvent>([&LM, this](const MenuEvent& event) {

        auto menu = LM.getEntityById(cmpId);

        if(!menu) return;
        CSound* cs = &LM.getComponent<CSound>(menu->get());

               
            if ( event.in == InputType::KeyDown_Enter && event.option == 0 ) {
                cs->getSoundData("Menus/menuComenzar").shouldPlay = true;
                if(cs->getSoundData("Menus/menuMusica").id != 0){
                    cs->getSoundData("Menus/menuMusica").shouldStop = true;
                }

            }

            if ( event. in == InputType::KeyReleased_A ||
             event. in == InputType::KeyReleased_D ||  
             (event. in == InputType::KeyReleased_ENTER && event.option != 0)) {
                cs->getSoundData("Menus/menuNavegar2").shouldPlay = true;

             }
       

    });
    
 }

void SoundSystemMenu::update(LevelManager& LM) {

    // Actualizar VCAs
    auto vca = LM.getSinglentonCMP<CVca>();
    for (const auto& [name, valuePtr] : vca.vcas) {
        soundEngine->setVCAVolume(name, *valuePtr);
    }

    // Iterar sobre todas las entidades con un CSound
    LM.foreach<SYSCMPs, SYSTAGs>([&](Entity& e, CSound& soundComponent) {

        auto scid = soundComponent.getUUID();

        for (std::size_t i = 0; i < soundComponent.soundCount; ++i) {
            auto& soundData = soundComponent.sounds[i];
            int sdid = soundData.id;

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

void SoundSystemMenu::updateLoadInstances(const int scid, const int sdid, SoundData& sd, SoundData& nsd) {
    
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

void SoundSystemMenu::deleteFromLS(const size_t scidToDelete) {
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

void SoundSystemMenu::loadSound(const std::size_t eid, const uint64_t scid, const int sdid, SoundData& sd) {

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

