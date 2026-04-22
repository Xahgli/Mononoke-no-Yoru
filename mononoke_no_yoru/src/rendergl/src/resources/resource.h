#pragma once

#include "../../../engine/render/rendertypes.h"
#include <string>

struct Resource{
    virtual void run() = 0;
    virtual std::string getName() noexcept = 0;
    virtual void setName(const std::string) = 0;
};