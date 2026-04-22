#pragma once
#include <fmod_studio.h>
#include <fmod.h>
#include <string>
#include <unordered_map>
#include "../game/utils/ISound.hpp"

#define ERR_CHECK(result, returnValue) \
    if ((result) != FMOD_OK) { \
        std::cerr << "FMOD Error: " << FMOD_ErrorString(result) \
                  << " (" << __FILE__ << ":" << __LINE__ << ")" << std::endl; \
        return returnValue; \
    }
struct EventInstanceUserData {
        bool isStopped = false;
    };

class FmodSoundEngine : public ISound{
public:

    static FmodSoundEngine& getInstance();

    void initialize() override;
    void loadBank(const std::string& bankName) override;
    void loadAllBanksInDirectory(const std::string& directoryPath) override;
    void loadEvent(const int scid, const int sdid, const std::string& eventName, const std::string& eventPath) override;
    void playEvent(const int eid, const int scid, const std::string& eventName) override;
    void stopEvent(const int eid, const int scid, const std::string& eventName) override;
    void deleteEventInstance(const int eid, const int scid, const std::string& eventName) override;
    void releaseEventInstances();
    int getPlaybackState(const int eid, const int scid, const std::string& eventName) override;
    void setListener(const CListener& cl) override;
    void update() override;
    void shutdown() override;
    void setVCAVolume(const std::string& vcaName, float volume) override;
    void set3DAttributes(const int, const int, vec3D<float> p, vec3D<float> v, vec3D<float> f, const std::string& eventName) override;
    bool is3D(const std::string& eventPath) override;
    void switchState(const int scid, const int sdid, const std::string& eventName, const bool state);
    std::size_t calculateHash(int scid, int sdid, const std::string& name) override;

private:
    FmodSoundEngine();
    ~FmodSoundEngine();

    FMOD_STUDIO_SYSTEM* system;
    FMOD_SYSTEM* coreSystem; 
    std::unordered_map<std::string, FMOD_STUDIO_EVENTDESCRIPTION*> eventDescriptions;
    std::unordered_map<std::size_t, FMOD_STUDIO_EVENTINSTANCE*> eventInstances;
    std::vector<std::pair<std::size_t, FMOD_STUDIO_EVENTINSTANCE*>> releaseInstances;
    std::vector<std::pair<std::size_t, EventInstanceUserData*>> userDataPool;
    std::unordered_map<std::string, FMOD_STUDIO_BANK*> banks;
};
