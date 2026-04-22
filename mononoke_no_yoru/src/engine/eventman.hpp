#pragma once

#include <game/cmps/collisions.hpp>
#include <game/utils/point3d.hpp>
#include <game/utils/vec3d.hpp>
#include <vector>
#include <algorithm>
#include <functional>
#include <array>
#include <cstdint>
#include "inputypes.h"

// Máximo número de tipos de eventos (ajústar conforme se declaren eventos)
constexpr size_t MAX_EVENT_TYPES = 36;

enum class EventScope { LOCAL, GLOBAL };

// -------------------------- Eventos globales--------------------------
struct ExitGameEvent {};
struct ChangeSceneEvent { std::size_t index; };

// -------------------------- Eventos locales --------------------------
struct PlayerMoveEvent { float moveX, moveY, vL; };
struct PlayerMoveEventSound { float moveX, moveY, vL; };
struct PlayerJumpEvent {};
struct PlayerShieldEvent {};
struct PlayerDashEvent {};
struct PlayerAttackEvent {};
struct PlayerChargedEvent {};
struct PlayerReleaseEvent {};
struct PlayerAction { std::uint16_t action; };
struct PlayerDeath {};
struct EnemyStateSound { std::size_t id1; bool state; };
struct EntityDeath { std::size_t id1; };
struct ColisionEvent { std::size_t id1, id2; };
struct BiteEvent { vec3D<float> pos{}; CCollider::OBB obb; float w; float h; float l; float dir;};
struct FireBulletEvent { vec3D<float> pos{}; float dir{}; float vMax{}; int dmg{0}; float slow{0}; int type{0};};
struct FireSpyderwebEvent { vec3D<float> pos{}; float dir{}; float vMax{}; int dmg{0};};
struct BombExplodeEvent { Point3D_t origen; float radio; };
struct MenuEvent { InputType in; int option; };
struct PowerUpEvent { std::size_t type; };
struct DoorOpen {std::size_t id1;};
struct DoorTime { std::size_t id1; float time; };
struct OpenChest {std::size_t id1;};
struct OpenDoor {std::size_t id1;};
struct DoorSwitch {};

// --------------------- EventManager Optimizadísimo Híbrido ---------------------
class EventManager {
public:
    using ListenerID = std::uint16_t;

    explicit EventManager(bool isGlobal = false) : isGlobal(isGlobal) {}

    // Suscribir un listener a un evento
    template<typename EventType>
    ListenerID subscribe(std::function<void(const EventType&)> callback) {
        size_t eventID = getEventID<EventType>();
        listeners[eventID].push_back({nextListenerID++, [callback](const void* event) {
            callback(*static_cast<const EventType*>(event)); // Cast seguro
        }});
        return nextListenerID - 1;
    }

    // Desuscribir un listener
    template<typename EventType>
    void unsubscribe(ListenerID id) {
        size_t eventID = getEventID<EventType>();
        auto& subs = listeners[eventID];
        for (auto& listener : subs) {
            if (listener.id == id) {
                listener.active = false; // Marcamos como inactivo en vez de eliminar de inmediato
                return;
            }
        }
    }

    // Emitir evento con opcion de propagarlo globalmente
    template<typename EventType>
    void emit(const EventType& event, EventScope scope = EventScope::LOCAL) {
        size_t eventID = getEventID<EventType>();

        // Notificar eventos locales
        for (auto& listener : listeners[eventID]) {
            if (listener.active) {
                listener.callback(&event);
            }
        }

        // Si es un EventManager local y se debe propagar, enviamos al eventmanager global
        if ( scope == EventScope::GLOBAL && !isGlobal ) {
            globalEventManager->globalEventQueue.push_back([event]() {
                    globalEventManager->emit(event);
                
            });
        }
    }
    
    void processGlobalEvents() {
    
        for (auto& event : globalEventQueue) {
            event(); // Ejecuta la lambda
        }

        globalEventQueue.clear(); // Elimina funciones ya ejecutadas
    }
    

    // Limpiar listeners inactivos periódicamente
    void cleanUp() {
        for (auto& subs : listeners) {
            subs.erase(
                std::remove_if(subs.begin(), subs.end(), [](const Listener& l) { return !l.active; }),
                subs.end()
            );
        }
    }

    // Asignar EventManager global
    static void setGlobalEventManager(EventManager* global) { globalEventManager = global; } 

private:

    struct Listener {
        ListenerID id;
        std::function<void(const void*)> callback;
        bool active = true; // Permite desuscribirse sin eliminar inmediatamente
    };

    std::array<std::vector<Listener>, MAX_EVENT_TYPES> listeners; // Almacena los listeners sin mapa hash
    ListenerID nextListenerID = 0;
    bool isGlobal {false};

    //Cola de eventos globales para ser llamados al final de cada frame
    std::vector<std::function<void()>> globalEventQueue;

    // Generar IDs únicos para cada tipo de evento en tiempo de compilación
    template<typename EventType>
    static size_t getEventID() {
        static size_t id = nextEventID++;
        return id;
    }

    static inline size_t nextEventID = 0;
    static inline EventManager* globalEventManager {nullptr};
};
