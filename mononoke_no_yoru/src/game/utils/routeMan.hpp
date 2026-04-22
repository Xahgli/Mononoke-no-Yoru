#pragma once

#include <string>
#include <array>
#include <fstream>
#include <iostream>

#include <nlohmann/json.hpp>

#include "../../engine/render/rendertypes.h"

namespace RouteMan {
    inline constexpr std::array<const char*, 10> names{
        "cube_3d", "sphere_3d", "linea", "tako_3d",
        "rectangle_2d", "capsule_3d", "shader", "shader_2d", "logo",
        "mc"
    };

    // JSON cargado una vez
    inline nlohmann::json& getJsonData() {
        static nlohmann::json jsonData;
        static bool loaded = false;
        
        if (!loaded) {
            std::ifstream str("./assets/objects/assetsInfo.json");
            if (!str.is_open()) {
                std::cerr << "Error: No se pudo abrir el archivo JSON\n";
                std::exit(1);
            }

            try {
                str >> jsonData;
                loaded = true;
            } catch (const nlohmann::json::exception& e) {
                std::cerr << "Error al parsear JSON: " << e.what() << '\n';
                std::exit(1);
            }
        }
        return jsonData;
    }

    inline std::string getRouteModel(RenderObjectType obj) {
        const auto& jsonData = getJsonData();
        return jsonData[names[static_cast<int>(obj)]]["model"]["path"];
    }

    inline std::string getRouteTexture(RenderObjectType obj) {
        const auto& jsonData = getJsonData();
        return jsonData[names[static_cast<int>(obj)]]["texture"]["path"];
    }

    inline std::string getRouteVertex(bool is3d) {
        const auto& jsonData = getJsonData();
        return is3d ? jsonData["shader"]["vertex"] : jsonData["shader_2d"]["vertex"];
    }

    inline std::string getRouteFragment(bool is3d) {
        const auto& jsonData = getJsonData();
        return is3d ? jsonData["shader"]["fragment"] : jsonData["shader_2d"]["fragment"];
    }

    inline std::string getNameModel(RenderObjectType obj) {
        const auto& jsonData = getJsonData();
        return jsonData[names[static_cast<int>(obj)]]["model"]["name"];
    }

    inline std::string getNameTexture(RenderObjectType obj) {
        const auto& jsonData = getJsonData();
        return jsonData[names[static_cast<int>(obj)]]["texture"]["name"];
    }

    inline std::string getNameShader(RenderObjectType obj) {
        return names[static_cast<int>(obj)];
    }
}
