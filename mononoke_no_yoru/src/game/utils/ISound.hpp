#pragma once

#include <string>
#include "../types.hpp"

class ISound {
public:
    virtual ~ISound() = default;

    // Inicialización del sistema de sonido
    virtual void initialize() = 0;

    // Carga de recursos
    virtual void loadBank(const std::string& bankName) = 0;
    virtual void loadAllBanksInDirectory(const std::string& directoryPath) = 0;
    virtual void loadEvent(const int scid, const int sdid, const std::string& eventName, const std::string& eventPath) = 0;

    // Control de reproducción
    virtual void playEvent(const int scid, const int sdid, const std::string& eventName) = 0;
    virtual void stopEvent(const int scid, const int sdid, const std::string& eventName) = 0;
    virtual void deleteEventInstance(const int scid, const int sdid, const std::string& eventName) = 0;
    virtual int getPlaybackState(const int scid, const int sdid, const std::string& eventName) = 0;



    virtual void setListener(const CListener& cl) = 0;
    virtual void set3DAttributes(const int scid, const int sdid, vec3D<float> p, vec3D<float> v, vec3D<float> f, const std::string& eventName) = 0;
    virtual bool is3D(const std::string& eventPath) = 0;
    virtual void switchState(const int scid, const int sdid, const std::string& eventName, const bool s) = 0;

    virtual std::size_t calculateHash(int scid, int sdid, const std::string& name) = 0;

    virtual void setVCAVolume(const std::string& vcaName, float volume) = 0;

    // Actualización del sistema
    virtual void update() = 0;

    // Liberación de recursos
    virtual void shutdown() = 0;
};

