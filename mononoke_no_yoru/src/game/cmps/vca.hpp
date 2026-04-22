#pragma once
#include <vector>
#include <string>

struct CVca {
    float gameVCA = 1.0f;     // Volumen del game
    float ambienceVCA = 1.0f; // Volumen ambiente
    float voicesVCA = 1.0f;   // Volumen de las voces
    float SFXVCA = 1.0f;      // Volumen de los efectos
    float musicVCA = 1.0f;    // Volumen de la música

    std::vector<std::pair<std::string, float*>> vcas = {
        {"gameVCA", &gameVCA},
        {"ambienceVCA", &ambienceVCA},
        {"voicesVCA", &voicesVCA},
        {"SFXVCA", &SFXVCA},
        {"musicVCA", &musicVCA}
    };
};
