#pragma once
#include <cstdint>

#include "../utils/path.hpp"
#include "ai.hpp"

struct BlackBoardComponent {
    float tx { 0.f }, ty { 0.f }, tz { 0.f };
    SB    behavior { SB::Seek };
    bool  tactive { false };
    // Entidad objetivo
    std::size_t         teid{};


};