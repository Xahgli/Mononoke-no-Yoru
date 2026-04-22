#pragma once
#include <string>
#include <tuple>
#include <vector>
#include <iostream>

struct Parametro {
    std::string nombre;
    float valor;

    Parametro(const std::string& nombre = "", float valor = 0.0f)
        : nombre(nombre), valor(valor) {}
    ~Parametro() = default;


};

struct SoundData {
    std::size_t id{nextID++};
    uint64_t componentID;
    std::string name;
    bool shouldPlay;
    bool playbackState;
    bool shouldStop;
    bool shouldDelete;
    std::array<Parametro, 8> parametros{}; // Lista de parámetros dinámicos

    inline static std::size_t nextID {1};

    SoundData() : name("default"), shouldPlay(false), playbackState(false), shouldStop(false), shouldDelete(false), parametros{} {} 
    SoundData(uint64_t componentID, const std::string& name, bool shouldPlay = false, bool playbackState = false, bool shouldStop = false, bool shouldDelete = false,  
              const std::array<Parametro, 8>& params = {})
        : componentID(componentID), name(name), shouldPlay(shouldPlay), playbackState(playbackState), shouldStop(shouldStop), shouldDelete(shouldDelete), parametros(params) {}

    ~SoundData() = default;

    void setParametro(const std::string& nombre, float valor) {
        for (auto& p : parametros) {
            if (p.nombre == nombre) {
                p.valor = valor; 
                return;
            }
        }
        for (auto& p : parametros) {
            if (p.nombre.empty()) { // Si la posición está vacía, usarla
                p.nombre = nombre;
                p.valor = valor;
                return;
            }
        } 
    }

    float getParametro(const std::string& nombre) const {
        for (const auto& p : parametros) {
            if (p.nombre == nombre) {
                return p.valor;
            }
        }
        return 0.0f; 
    }
};
