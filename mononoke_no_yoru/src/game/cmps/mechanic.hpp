#pragma once

typedef enum {
    ACT_SHOCK = 0,          // descarga electrica
    ACT_BARRIER = 1,        // barrera/escudo
    ACT_SHOOT = 2,          // disparo
    ACT_BOOM = 3,           // bomba
    ACT_MOVE = 4,           // telequinesis
    ACT_BIGSHOCK = 5,       // ataque cargada
    ACT_DASH = 6,           // Mini tp
    ACT_IDLE = 7,
    ACT_CHARGING = 8,       // Cargando ataque poderoso
    ACT_RELEASE = 9,        // Soltar la carga
    ACT_INTERACT = 10,      // Interactuar con un NPC o interruptor
    ACT_PREVOPTION = 11,    // Elegir opcion de dialogo anterior
    ACT_NEXTOPTION = 12     //Elegir opcion de dialogo siguente
}actionTypes;

typedef enum  {
        MELE
    ,   RANGE
}Modes;

struct CMechanic{
    struct AbilityData{
        float manaCost{};   // Coste de mana de la habilidad
        float regenPerct{}; //Porcentaje del coste de mana que se regenera
    };

    bool isCharged{false};
    bool actionOn{false};
    bool doAction{false};
    bool charged{false};

    bool canInteract{false};
    bool seenBySign{false};
    bool seenByNPC{false};
    bool seenBySwitch{false};
    bool seenByLckdDoor{false};
    bool moveLckdDoor{false};
    bool seenByChest{false};
    bool getItemChest{false};

    float chargingTime {0.f};
    
    actionTypes currentAction{ACT_IDLE};
    Modes       currentMode     { MELE };
    
    // Datos del coste de las habilidades
    AbilityData shock{20, 0.6f}; 
    AbilityData bigShock{0.1f, 0.f}; 
    AbilityData barrier{10, 1.f}; 
    AbilityData shoot{15, 0.8f}; 
    AbilityData dash{30, 0.8f}; 


    //static constexpr std::array ACT_names { "ACT_SHOCK", "ACT_BARRIER", "ACT_SHOOT", "ACT_BOOM", "ACT_MOVE", "ACT_BIGSHOCK"};
};