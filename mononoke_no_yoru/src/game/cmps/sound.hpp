#pragma once
#include <string>
#include <array>
#include <iostream>
#include "../utils/soundData.hpp"
#include <atomic>  
#include <algorithm>  
#include <cstdint>  // Para uint64_t

struct CSound {
    std::array<SoundData, 32> sounds{};
    std::array<std::string, 32> soundNames{};  
    size_t soundCount = 0;

    // UUID único usando atomic
    
private:
    uint64_t uuid;  
    static inline std::atomic<uint64_t> NEXT_UUID{1};  // Inicia en 1

public:
    CSound() : uuid(NEXT_UUID.fetch_add(1)) {}  // Constructor correcto

    uint64_t getUUID() const { return uuid; }

    void addSound(const std::string& soundName, bool shouldPlay = false, 
                bool playbackState = false, bool shouldStop = false, 
                bool shouldDelete = false, 
                const std::array<Parametro, 8>& parametros = {}) 
    {
        if (soundCount < sounds.size()) {
            sounds[soundCount] = SoundData(
                uuid,  // Usar UUID como identificador único
                soundName, 
                shouldPlay, 
                playbackState, 
                shouldStop, 
                shouldDelete, 
                parametros
            );
            soundNames[soundCount] = soundName;
            soundCount++;
        } else {
            std::cerr << "Error: Límite de sonidos alcanzado (32)." << std::endl;
        }
    }

    SoundData& getSoundData(const std::string& soundName) {
        auto it = std::find(soundNames.begin(), soundNames.begin() + soundCount, soundName);
        if (it != soundNames.begin() + soundCount) {
            return sounds[std::distance(soundNames.begin(), it)];
        }
        throw std::out_of_range("Sound name not found: " + soundName);
    }
};