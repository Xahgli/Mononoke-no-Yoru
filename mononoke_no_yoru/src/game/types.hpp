#pragma once

#define DEBUG_LOG(x) std::cout <<"[DEBUG] " << x << "\n";

#include "./cmps/physics.hpp"
#include "./cmps/vca.hpp"
#include "./cmps/lifet.hpp"
#include "./cmps/cooldown.hpp"
#include "./cmps/debugboard.hpp"
#include "./cmps/render.hpp"
#include "./cmps/health.hpp"
#include "./cmps/state.hpp"
#include "./cmps/mana.hpp"
#include "./cmps/ability.hpp"
#include "./cmps/percept.hpp"
#include "./cmps/collisions.hpp"
#include "./cmps/ai.hpp"
#include "./cmps/blackboard.hpp"
#include "./cmps/sound.hpp"
#include "./cmps/spawn.hpp"
#include "./cmps/damage.hpp"
#include "./cmps/mechanic.hpp"
#include "./cmps/listener.hpp"
#include "./cmps/dialogue.hpp"
#include "./cmps/cam.hpp"
#include "./cmps/switch.hpp"
#include "./cmps/powerUp.hpp"
#include "./cmps/door.hpp"
#include "./cmps/inventory.hpp"
#include "./cmps/navmesh.hpp"
#include "./cmps/pathfinder.hpp"
#include "./cmps/light.hpp"
#include "./cmps/trigger.hpp"
#include "./utils/tipelist.hpp"
#include "./utils/vec3d.hpp"
#include "../engine/entityman.hpp"
#include "../engine/levelman.hpp"
#include "../engine/fmodse.h"
#include "../engine/inputypes.h"

struct TPlayer{};
struct TEnemy{};
struct TMenu{};
struct TWorld{};
struct TBullet{};
struct TGenericEnemy{};
struct TTakoyaki{};
struct TBounce{};
struct TGravityAffected{};
struct TMechanic{};
struct TBomb{};
struct TDoDamage{};
struct TDestroyOnImpact{};
struct TDraggable{};
struct TPush{};
struct TSlows{};
struct TShield{};
struct TBatack{};
struct TPowerAtt{};
struct TAnimation{};
struct TWall{};
struct TFloor{};
struct TKnockUp{};
struct TNPC{};
struct TExplosion{};
struct TDestroyable{};
struct TPassiveCollider{};
struct TActiveCollider{};
struct TSwitchH{};
struct TSwitchInt{};
struct TDoor{};
struct TBox{};
struct THealthPack{};
struct TManaPack{};
struct TCoin{};
struct TSpyder{};
struct TSpyderweb{};
struct TSign{};
struct TCamCollider{};
struct TCam{};

using CMPS = MP::TypeList<CHealth,CRender,CPhysics, AIComponent, CCollider, CPerception, 
                        CSound, CSpawn, CCooldown, CLifeTime, CMana, CAbility, CDialogue, 
                        CState, CDamage, CSwitch, CDoor, CInventory, CLight, CPowerUp, CPathfinder, CTrigger>; // Lista de componentes

using SGTCMPS = MP::TypeList<BlackBoardComponent,DebugBoardComponent, CMechanic,CListener, CVca, CCam, CNavMesh>;                         // Lista de los componentes singlenton

using TAGS = MP::TypeList<TPlayer, TBullet, TEnemy, TMenu, TWorld, TGenericEnemy, TTakoyaki, TBounce, TGravityAffected, 
                            TMechanic, TBomb, TDoDamage, TDestroyOnImpact, TDraggable, TShield, TBatack, TAnimation, 
                            TPush, TWall, TFloor, TSlows, TPowerAtt, TKnockUp, TNPC, TExplosion, TDestroyable, 
                            TPassiveCollider, TActiveCollider, TSwitchH, TSwitchInt, TDoor, TBox, THealthPack, TManaPack, 
                            TCoin, TSpyder, TSpyderweb, TSign, TCamCollider, TCam>; // Lista de los tags


using LevelManager = EterGE::LevelManager<CMPS, TAGS, SGTCMPS, 650>;
using EntityManager = LevelManager::EntityManager_t;
using Entity        = LevelManager::Entity;