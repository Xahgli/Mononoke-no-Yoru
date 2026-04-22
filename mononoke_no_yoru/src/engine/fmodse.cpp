    #include "fmodse.h"
    #include <fmod_errors.h>
    #include <stdexcept>
    #include <iostream>
    #include <filesystem>
    #include <string>
    #include <unistd.h>

    

    FMOD_RESULT F_CALLBACK eventCallback(
        FMOD_STUDIO_EVENT_CALLBACK_TYPE type,
        FMOD_STUDIO_EVENTINSTANCE* event,
        void* )
    {
        if (type == FMOD_STUDIO_EVENT_CALLBACK_STOPPED) {
            // Obtener el user data asociado a la instancia
            EventInstanceUserData* data = nullptr;
            FMOD_RESULT res = FMOD_Studio_EventInstance_GetUserData(event, reinterpret_cast<void**>(&data));
            if (res == FMOD_OK && data) {
                data->isStopped = true;
                //std::cout << "Callback: Evento detenido, marcado para liberación: " << event << std::endl;
            }
        }
        return FMOD_OK;
    }


    namespace fs = std::filesystem;

    FmodSoundEngine::FmodSoundEngine() : system(nullptr), coreSystem(nullptr) {}
    FmodSoundEngine::~FmodSoundEngine() { shutdown(); }

    FmodSoundEngine& FmodSoundEngine::getInstance() {
        static FmodSoundEngine instance;
        return instance;
    }

    void FmodSoundEngine::initialize() {

        eventDescriptions.reserve(128);
        eventInstances.reserve(128);
        releaseInstances.reserve(32);
        userDataPool.reserve(64);

        /*
            FMOD_DEBUG_LEVEL_NONE	    No muestra nada
            FMOD_DEBUG_LEVEL_ERROR	    Solo errores
            FMOD_DEBUG_LEVEL_WARNING	Errores y advertencias
            FMOD_DEBUG_LEVEL_LOG	    Información detallada
        */

        FMOD_Debug_Initialize(FMOD_DEBUG_LEVEL_WARNING, FMOD_DEBUG_MODE_TTY, nullptr, nullptr);

        FMOD_Studio_System_Create(&system, FMOD_VERSION);
        if (!system) {
            throw std::runtime_error("FMOD system creation failed.");
        }

        FMOD_Studio_System_GetCoreSystem(system, &coreSystem);
        if (!coreSystem) {
            throw std::runtime_error("FMOD core system retrieval failed.");
        }

        FMOD_RESULT result = FMOD_Studio_System_Initialize(system,1024, FMOD_STUDIO_INIT_LIVEUPDATE, FMOD_INIT_NORMAL | FMOD_INIT_PROFILE_ENABLE, nullptr);
        ERR_CHECK(result, );
        
    }

    void FmodSoundEngine::loadBank(const std::string& bankName) {
        FMOD_STUDIO_BANK* bank = nullptr;

        std::string fullPath = "assets/bank/Desktop/" + bankName + ".bank";

        FMOD_RESULT result = FMOD_Studio_System_LoadBankFile(system, fullPath.c_str(), FMOD_STUDIO_LOAD_BANK_NORMAL, &bank);
        ERR_CHECK(result, );

        banks[bankName] = bank;  
    }

    void FmodSoundEngine::loadAllBanksInDirectory(const std::string& directoryPath) {
        try {
            if (!fs::exists(directoryPath) || !fs::is_directory(directoryPath)) {return;}
            for (const auto& entry : fs::directory_iterator(directoryPath)) {
                if (entry.is_regular_file() && entry.path().extension() == ".bank") {
                    std::string bankFileName = entry.path().stem().string(); 
                    loadBank(bankFileName);  
                }
            }
        } catch (const std::exception& e) {}
    }

    void FmodSoundEngine::loadEvent(const int scid, const int sdid, const std::string& eventName, const std::string& eventPath) {

        FMOD_STUDIO_EVENTDESCRIPTION* eventDescription = nullptr;

        auto dc = eventDescriptions.find(eventName);
        if (dc != eventDescriptions.end()) {
            eventDescription = dc->second;
        } else {
            FMOD_RESULT result = FMOD_Studio_System_GetEvent(system, eventPath.c_str(), &eventDescription);
            ERR_CHECK(result, );

            eventDescriptions[eventName] = eventDescription;

        }

        std::size_t hashKey = calculateHash(scid, sdid, eventName);
        FMOD_STUDIO_EVENTINSTANCE* eventInstance = nullptr;

        auto it = eventInstances.find(hashKey);
        if (it == eventInstances.end()){
            FMOD_RESULT result = FMOD_Studio_EventDescription_CreateInstance(eventDescription, &eventInstance);
            ERR_CHECK(result, );

            result = FMOD_Studio_EventInstance_SetCallback(eventInstance, eventCallback, FMOD_STUDIO_EVENT_CALLBACK_STOPPED);
            ERR_CHECK(result, );

            EventInstanceUserData* userData = new EventInstanceUserData();
            result = FMOD_Studio_EventInstance_SetUserData(eventInstance, userData);
            ERR_CHECK(result, );

            userDataPool.emplace_back(hashKey, userData);
            eventInstances[hashKey] = eventInstance;
        }

    }

    void FmodSoundEngine::playEvent(const int scid, const int sdid, const std::string& eventName) {
        std::size_t hashKey = calculateHash(scid, sdid, eventName);

        auto it = eventInstances.find(hashKey);
        if (it == eventInstances.end()) {
            std::cerr << "Event " << eventName << " not found!\n";
            return;
        }

        FMOD_STUDIO_EVENTINSTANCE* eventInstance = it->second;

        FMOD_RESULT result = FMOD_Studio_EventInstance_Start(eventInstance);
        ERR_CHECK(result, );

        FMOD_STUDIO_PLAYBACK_STATE pbs;
        FMOD_Studio_EventInstance_GetPlaybackState(eventInstance, &pbs);
        //std::cout << "Reproduciendo sonido: " << scid << "  " << sdid << "  " << eventName << "  " << eventInstance << std::endl;
    }

    void FmodSoundEngine::stopEvent(const int scid, const int sdid, const std::string& eventName) {
        std::size_t hashKey = calculateHash(scid, sdid, eventName);
        auto it = eventInstances.find(hashKey);

        if (it == eventInstances.end()) {
            std::cerr << "Event " << eventName << " not found!\n";
            return;
        }

        FMOD_STUDIO_EVENTINSTANCE* eventInstance = it->second;
        FMOD_STUDIO_PLAYBACK_STATE pbs;

        FMOD_RESULT result = FMOD_Studio_EventInstance_GetPlaybackState(eventInstance, &pbs);
        if (result != FMOD_OK) {
            std::cerr << "Error al obtener el estado de reproducción del evento." << std::endl;
            return;
        }

        if (pbs == FMOD_STUDIO_PLAYBACK_PLAYING) {
            result = FMOD_Studio_EventInstance_Stop(eventInstance, FMOD_STUDIO_STOP_ALLOWFADEOUT);
            if (result != FMOD_OK) {
                std::cerr << "Error al detener el evento " << eventName << std::endl;
            } else {
                //std::cout << "Evento detenido correctamente: " << eventName << std::endl;
            }
        }
    }

    void FmodSoundEngine::switchState(const int scid, const int sdid, const std::string& eventName, const bool state){
       
        std::size_t hashKey = calculateHash(scid, sdid, eventName);  
        auto it = eventInstances.find(hashKey);

        if (it == eventInstances.end()) {return;}
        
        float v  = 0.0f;
        float fv = 0.0f;
        FMOD_RESULT result = FMOD_Studio_EventInstance_GetParameterByName(it->second, "Estado", &v, &fv);
        
        if(result == FMOD_OK) {  

        //std::cout << "ESTADO:   " << state << std::endl;
        
            if(state){
                result = FMOD_Studio_EventInstance_SetParameterByName(it->second, "Estado", 1.0f, true);
                if(result != FMOD_OK){
                    ERR_CHECK(result, );
                }
            } else{
                result = FMOD_Studio_EventInstance_SetParameterByName(it->second, "Estado", 0.0f, true);
                if(result != FMOD_OK){
                    ERR_CHECK(result, );
                }
            }
        }
    }

    void FmodSoundEngine::deleteEventInstance(const int scid, const int sdid, const std::string& eventName) {
        std::size_t hashKey = calculateHash(scid, sdid, eventName);  
        auto it = eventInstances.find(hashKey);

        if (it == eventInstances.end()) {return;}

        releaseInstances.emplace_back(it->first, it->second);
        eventInstances.erase(it);

    }

    void FmodSoundEngine::releaseEventInstances() {
        for (auto it = releaseInstances.begin(); it != releaseInstances.end(); ) {
            auto pair = *it;

            EventInstanceUserData* data = nullptr;
            FMOD_RESULT res = FMOD_Studio_EventInstance_GetUserData(pair.second, reinterpret_cast<void**>(&data));

            if (res == FMOD_OK && data && data->isStopped) {
                FMOD_RESULT result = FMOD_Studio_EventInstance_Release(pair.second);
                if (result != FMOD_OK) {
                    std::cerr << "Error al liberar la instancia: " << result << std::endl;
                }

                for (auto itt = userDataPool.begin(); itt != userDataPool.end(); ) {
                    auto pairU = *itt;

                    if(pairU.first == pair.first){
                        if(pairU.second){
                            delete pairU.second;
                        }
                        userDataPool.erase(itt);
                    } else {++itt;}
                }
                it = releaseInstances.erase(it);
            } else {
                float v = 0.0f;
                float fv = 0.0f;
                FMOD_RESULT result = FMOD_Studio_EventInstance_GetParameterByName(pair.second, "Stop", &v, &fv);
                if(result == FMOD_OK) {  
                    if(v == 0){
                        result = FMOD_Studio_EventInstance_SetParameterByName(pair.second, "Stop", 1.0f, true);
                        if(result != FMOD_OK){
                            ERR_CHECK(result, );
                        }
                    }
                }
                ++it;
            }
        }
    }

    int FmodSoundEngine::getPlaybackState(const int scid, const int sdid, const std::string& eventName) {
        std::size_t hashKey = calculateHash(scid, sdid, eventName);
        auto it = eventInstances.find(hashKey);
        if (it == eventInstances.end() || it->second == nullptr) {
            std::cerr << "getPlaybackState: El evento '" << eventName << "' no se encontró o es nulo." << std::endl;
            return false;
        }
        
        FMOD_STUDIO_EVENTINSTANCE* eventInstance = it->second;
        FMOD_STUDIO_PLAYBACK_STATE pbs;
        FMOD_RESULT result = FMOD_Studio_EventInstance_GetPlaybackState(eventInstance, &pbs);
        if (result != FMOD_OK) {
            std::cerr << "getPlaybackState: Error al obtener el estado de reproducción: " << FMOD_ErrorString(result) << std::endl;
            return false;
        }
        
        return (pbs == FMOD_STUDIO_PLAYBACK_PLAYING);
    }


    void FmodSoundEngine::setVCAVolume(const std::string& vcaName, float volume){
        FMOD_STUDIO_VCA* vca = nullptr;
        if (FMOD_Studio_System_GetVCA(system, ("vca:/" + vcaName).c_str(), &vca) == FMOD_OK) {
            FMOD_Studio_VCA_SetVolume(vca, volume);
        }
    }

    void FmodSoundEngine::setListener(const CListener& cl) {

        FMOD_3D_ATTRIBUTES attr;

        attr.position = { cl.attributes.position.x(), cl.attributes.position.y(), cl.attributes.position.z() };
        attr.velocity = { cl.attributes.velocity.x(), cl.attributes.velocity.y(), cl.attributes.velocity.z() };
        attr.forward = { cl.attributes.forward.x(), cl.attributes.forward.y(), cl.attributes.forward.z() };
        attr.up = { cl.attributes.up.x(), cl.attributes.up.y(), cl.attributes.up.z() };
        
        FMOD_RESULT result = FMOD_Studio_System_SetListenerAttributes(system, 0, &attr, nullptr);
        
        ERR_CHECK(result, );

    }

    void FmodSoundEngine::set3DAttributes(const int scid, const int sdid, vec3D<float> p, vec3D<float> v, vec3D<float> f, const std::string& eventName) {

        FMOD_3D_ATTRIBUTES attr;

        attr.position = { p.x(), p.y(), p.z() };
        attr.velocity = { v.x(), v.y(), v.z() };
        attr.forward = { f.x(), f.y(), f.z() };
        attr.up = { 0, 1, 0 };

        std::size_t hashKey = calculateHash(scid, sdid, eventName);  

        auto it = eventInstances.find(hashKey);
        if (it == eventInstances.end()) {return;}
        
        auto result = FMOD_Studio_EventInstance_Set3DAttributes(it->second, &attr);
        ERR_CHECK(result, );

    }


    bool FmodSoundEngine::is3D(const std::string& eventPath){

        FMOD_STUDIO_EVENTDESCRIPTION* eventDescription = nullptr;
        auto result = FMOD_Studio_System_GetEvent(system, eventPath.c_str(), &eventDescription);

        FMOD_BOOL is3D;  
        result = FMOD_Studio_EventDescription_Is3D(eventDescription, &is3D);
        ERR_CHECK(result, false);

        return is3D;
    }

    std::size_t FmodSoundEngine::calculateHash(int scid, int sdid, const std::string& name) {
        return std::hash<int>()(scid) ^ (std::hash<int>()(sdid) << 1) ^ (std::hash<std::string>()(name) << 2);
    }

    void FmodSoundEngine::update() {
        if (system) FMOD_Studio_System_Update(system);
        releaseEventInstances();
        //  std::cout << "Contador de EventDescriptions: " << eventDescriptions.size() << std::endl;
        //  std::cout << "Contador de EventInstances: " << eventInstances.size() << std::endl;
        //  std::cout << "Contador de releaseEventInstances: " << releaseInstances.size() << std::endl;
        //  std::cout << "Contador de userDataPool: " << userDataPool.size() << std::endl;
    }

    void FmodSoundEngine::shutdown() {

        for (auto& pair : releaseInstances) {
            EventInstanceUserData* data = nullptr;
            FMOD_Studio_EventInstance_GetUserData(pair.second, reinterpret_cast<void**>(&data));
            if (data) {
                delete data; 
            }
            FMOD_Studio_EventInstance_Release(pair.second);
        }

        for (auto& [_, eventInstance] : eventInstances) {
            EventInstanceUserData* data = nullptr;
            FMOD_Studio_EventInstance_GetUserData(eventInstance, reinterpret_cast<void**>(&data));
            if (data) {
                delete data;  
            }
            FMOD_Studio_EventInstance_Release(eventInstance);
        }

        for (auto& [_, eventDescription] : eventDescriptions) {
            FMOD_Studio_EventDescription_ReleaseAllInstances(eventDescription);
        }
        for (auto& [_, bank] : banks) {
            FMOD_Studio_Bank_Unload(bank);
        }

        releaseInstances.clear();
        userDataPool.clear();
        eventInstances.clear();
        eventDescriptions.clear();
        banks.clear();

        if (system) {
            FMOD_Studio_System_Release(system);
            system = nullptr;
        }
    }