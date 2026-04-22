#pragma once
#include <algorithm>
#include <array>
#include "../types.hpp"

class SoundSystem {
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
    void init(LevelManager&, ISound*);
    void update(LevelManager& LM);

    using SYSCMPs = MP::TypeList<CSound>;
    using SYSTAGs = MP::TypeList<>;

private:
    ISound* soundEngine; 

    void updateLoadInstances(const int, const int, SoundData&, SoundData&);
    void loadSound(const std::size_t, const uint64_t, const int, SoundData& sd);
    void deleteFromLS(const size_t scidToDelete);
    void updateListener(LevelManager& LM);
    vec3D<float> calculateForwardVector(float orientation);
};