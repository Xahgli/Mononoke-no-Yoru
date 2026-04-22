#pragma once
#include "../types.hpp"
// Para leer los JSON
#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>
#include <filesystem>

struct DialogueSystem{

    using SCMPs = MP::TypeList<CDialogue>;
    using STAGs = MP::TypeList<>;

    using json = nlohmann::json;

    void init(LevelManager&) noexcept;
    void changeOption(CDialogue&);
    void nextDial(CDialogue&, CDialogue&);
    void checkReputation(LevelManager&, CDialogue&);
    void update(LevelManager&, float) noexcept;
};