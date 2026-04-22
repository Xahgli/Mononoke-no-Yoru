#pragma once
#include <functional>

struct CTrigger {
    std::function<void()> onEnter;
};