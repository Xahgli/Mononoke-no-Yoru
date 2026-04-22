#pragma once
#include <cstdint>
#include <array>
#include "../utils/path.hpp"

enum class SB : uint16_t {
        Arrive = 0
    ,   Seek
    ,   Flee
    ,   Avoid
    ,   Persue
    ,   FollowPath
    ,   Wandering
};



struct AIComponent {

    struct DebugInfo {
        const char* action { "None" };
        int r, g, b, a;
    };

    using index_type    = std::uint32_t;
    using gen_type      = index_type;
    using key_type      = struct { index_type id; gen_type gen; };

    float tx { 0 }, ty { 0 }, tz { 0 };
    float tdistance { 0 };
    bool tactive { true };
    
    float arrivalRadius { 1.f  };
    float time2arrive   { 0.5f };

    SB    behaviour { SB::Arrive };
    DebugInfo debug { "None", 0, 0, 0, 255 };

    // Perception time (cooldown)
    float perception_time { 0.1f }; // Frecuencia inversa
    float accumulated_dt  { 0.0f };

    // Entidad objetivo
    std::size_t         teid{};

    // ID del  Behaviourtree
    key_type BTId {};

    // Distancias y zonas seguras
    float safe_distance{ 20 };
    float radio_distance {0};
    float max_distance{ safe_distance + radio_distance };
    float min_distance{ safe_distance - radio_distance };

    bool colision { false };
    bool chargin { false };

    Path_t path{};

    static constexpr std::array SB_names { "Arrive", "Seek", "Flee", "Avoid", "Persue", "FollowPath", "Wandering"};

};