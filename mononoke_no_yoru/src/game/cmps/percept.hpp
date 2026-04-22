#pragma once
#include <game/utils/vec3d.hpp>

enum visionTypes{
    VISION_RADIUS = 0,
    VISION_CONE
};

struct CPerception{
    // --------------------------------------------------------------------------------
    // PERCEPCION VISUAL
    // --------------------------------------------------------------------------------
    float r{0};                      // Size del radio de vision
    float fov{0}, visionDistance{0}; // FOV y distancia maxima de vision de cono
    visionTypes type{VISION_RADIUS}; // Tipo de vision
    bool seen{false};                // Flag si ha visto al jugador
    bool prevSeen{false};            // Flag si ha visto al jugador
    bool boosted{false};             // Flag si su vision esta mejorada

    static constexpr std::array VIS_names { "VISION_RADIUS", "VISION_CONE"};
    // --------------------------------------------------------------------------------
    // PERCEPCION AUDITIVA
    // --------------------------------------------------------------------------------
    bool hearing        { false };   // Flag para saber si ha odio al jugador
    float hearing_range { 40 };      // Rango de esucha
    vec3D<float> lastHearPos {};    // Ultima posicion donde esucho

};