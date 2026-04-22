#pragma once
#include <vector>
#include <string>

struct DialogueOptions{
    std::string text;
    int nextDial{0};
    int repChange{0};
};

struct Dialogue{
    std::string text;
    std::vector<DialogueOptions> options;
    bool endsDial{false};
    int repNeeded{0};
    int selOption{0};
    int charIndex{0};
    float tspeed{0.05f};
    float ttimer{0.0f};
    bool textCompleted{false};
};

struct CDialogue{
    std::string charName;
    bool dialogueOn{false};
    bool canInteract{false};
    bool passDial{false};
    bool prevOpt{false};
    bool nextOpt{false};
    bool repChecked{false};
    int dialIndex{0};
    int reputation{0};
    int minRep{0};
    int maxRep{0};
    std::string path{""};
    std::vector<Dialogue> dialogues{};
    Dialogue* current{nullptr};
};