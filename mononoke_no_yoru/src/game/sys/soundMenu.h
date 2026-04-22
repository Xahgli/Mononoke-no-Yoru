#pragma once

#include "sound.h"

class SoundSystemMenu : public SoundSystem {
public:

    struct sound
    {
        size_t eid;
        uint64_t scid;
        SoundData sd;

        sound(const std::size_t eid, const uint64_t scid, SoundData sd) : eid(eid), scid(scid), sd(sd) {}
    };

    std::vector<std::string> loadedSounds;  
    std::vector<sound> loadedInstances;  
    void init(LevelManager&, ISound*, std::size_t);
    void update(LevelManager& LM);

    using SYSCMPs = MP::TypeList<CSound>;
    using SYSTAGs = MP::TypeList<>;

private:
    ISound* soundEngine; 
    std::size_t cmpId;

    void updateLoadInstances(const int, const int, SoundData&, SoundData&);
    void loadSound(const std::size_t, const uint64_t, const int, SoundData& sd);
    void deleteFromLS(const size_t scidToDelete);

};
