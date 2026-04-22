#pragma once

struct CMana{
    float maxMana{};      // Máximo mana
    float currentMana{};  // Mana actual
    float regenFactor{};  // Porcentaje del costo que se regenera tras gastar mana
    float accumulated_dt{0.0f};
    float regenInterval{0.0f};
};

