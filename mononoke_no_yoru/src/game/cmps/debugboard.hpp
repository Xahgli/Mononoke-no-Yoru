#pragma once

#include <cstdint>

struct DebugBoardComponent {
    int fps { 60 };
    bool showDebugCross { false };
    bool pause { false };
    bool showDebugUI { false };
    bool showColliders { false };
    bool enableAI { true };

};