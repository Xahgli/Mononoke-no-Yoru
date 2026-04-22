#pragma once
#include <game/sys/physics.h>
#include <game/sys/render.h>
#include <game/sys/mana.h>
#include <game/sys/input.h>
#include <game/sys/ai.h>
#include <game/sys/debuff.h>
#include <game/sys/collisions.h>
#include <game/sys/perception.h>
#include <game/sys/aiBasic.h>
#include <game/sys/bullet.h>
#include <game/sys/soundGame.h>
#include <game/sys/health.h>
#include <game/sys/mechanics.h>
#include <game/sys/cooldown.h>
#include <game/sys/lifet.h>
#include <game/sys/dialogue.h>
#include <game/sys/cam.h>
#include <game/sys/puzzle.h>
#include <game/sys/door.h>
#include <game/sys/chest.h>
#include <game/sys/powerUp.h>
#include <game/sys/pathfinding.h>
#include <game/types.hpp>
#include <engine/fabric.hpp>
#include <engine/aiman.hpp>
#include "scene.h"

class Final : public Scene
{
public:
    Final(FacadeMan&);
    ~Final();
    void initLevel();
    void update(std::stack<InputType>&) override;

private:
    // ----------------------------------------------------
    // Declaracion de los sistemas
    // ----------------------------------------------------
    RenderSystem        renSys; 
    PhysicsSystem       phySys{};
    userInputSystem     inputSys{};
    AISystem            AISys{};
    PerceptionSystem    percepSys{};
    AIBasicSystem       AIBasSys{};
    BulletSystem        BullSys{};
    SoundSystemGame     soundSys;
    CollisionSystem     ColSys{}; 
    MechanicsSystem     MechSys{};
    HealthSystem        HealthSys{};
    CooldownSystem      cooldSys{};
    LifeTimeSystem      lifetSys{};
    ManaSystem          manaSys{};
    DebuffSystem        debuffSys{};
    DialogueSystem      dialSys{};
    CamSystem           camSystem{};
    PuzzleSystem        puzSys{};
    DoorSystem          doorSys{};
    ChestSystem         chestSys{};
    PowerUpSystem       powerUpSys{};
    PathfindingSystem   pathSys{};

    //-------------------------------------------------------
    LevelManager LM{};
    AIManager AIM{LM};
    Fabrica fabric;
    ISound* isound;

};
