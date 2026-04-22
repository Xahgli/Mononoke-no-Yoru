#pragma once

#include <nlohmann/json.hpp>

#include <engine/btmap.hpp>

// Arbol de comportamiento
#include <game/utils/bt/behaviourtree.hpp>

// Nodos compositores
#include <game/utils/bt/compositores/nodeselector.hpp>
#include <game/utils/bt/compositores/nodesequence.hpp>
// Nodos accion
#include <game/utils/bt/actions/actionpatrol.hpp>
#include <game/utils/bt/actions/actionflee.hpp>
#include <game/utils/bt/actions/actionface.hpp>
#include <game/utils/bt/actions/actionshoot.hpp>
#include <game/utils/bt/actions/actionpersue.hpp>
#include <game/utils/bt/actions/actionseek.hpp>
#include <game/utils/bt/actions/actionwander.hpp>
#include <game/utils/bt/actions/actionspyderweb.hpp>
#include <game/utils/bt/actions/actioncharge.hpp>
#include <game/utils/bt/actions/actionbite.hpp>
// Nodos condicion
#include <game/utils/bt/conditions/conditionseeplayer.hpp>
#include <game/utils/bt/conditions/conditionpercive.hpp>
#include <game/utils/bt/conditions/conditioncanshoot.hpp>
#include <game/utils/bt/conditions/conditionsafezone.hpp>
#include <game/utils/bt/conditions/conditiontoofar.hpp>
#include <game/utils/bt/conditions/conditioncanshoot.hpp>
#include <game/utils/bt/conditions/conditionhear.hpp>
#include <game/utils/bt/conditions/conditionplayerroot.hpp>
// Nodos decoradores
#include <game/utils/bt/decoradores/nodeabort.hpp>
#include <game/utils/bt/decoradores/nodetimeout.hpp>
#include <game/utils/bt/decoradores/nodeinverter.hpp>

struct AIManager {

    using Container_t = BTMap<BehaviourTree,10>;
    using Key_t       = AIComponent::key_type; 

    AIManager(LevelManager& LM) {
        LM.suscribirse<EntityDeath>([&LM,this](EntityDeath const& event) {
            auto e = LM.getEntityById(event.id1);
            if (!e || !e->get().hasComponent<AIComponent>()) return;

            auto& ai = LM.getComponent<AIComponent>(*e);
            erase(ai.BTId); 
        });
    }
    // -------------------------------------------------
    // Crea un BT de ushi en el slotmap y devuelve la key
    // -------------------------------------------------
    Key_t createUshiBT(LevelManager& LM) {
        auto key = BTcontainer_.push_back(BehaviourTree{});

        BehaviourTree& tree = BTcontainer_[key];
        // Crear el arbol arbolado
        // Secuencia derecha, morder
        auto* node_bite = &tree.createNode<BTActionBite>();
        auto* node_persue = &tree.createNode<BTActionPersue>();
        auto* node_can_shoot2 = &tree.createNode<BTConditionCanShoot>();
        auto * aborto_persue = &tree.createNode<BTNodeAbort>(node_can_shoot2,node_persue);
        auto* seq_bite = &tree.createNode<BTNodeSequence>(aborto_persue,node_bite);

        // Secuencia central
        
        // Secuencia de carga
        auto* node_charge = &tree.createNode<BTActionCharge>(&LM);
        auto* node_player_root = &tree.createNode<BTConditionIsPlayerRoot>();
        auto* timeout = &tree.createNode<BTNodeTimeout>(node_player_root, 1.5f);
        auto* seq_carga = &tree.createNode<BTNodeSequence>(timeout,node_charge);

        // SECUENCIA de disparar
        auto* node_shoot = &tree.createNode<BTActionSpyderweb>();
        auto* node_face = &tree.createNode<BTActionFace>();
        auto* node_can_shoot = &tree.createNode<BTConditionCanShoot>();
        auto* seq_disparo = &tree.createNode<BTNodeSequence>(node_can_shoot,node_face,node_shoot);

        auto* seq_central = &tree.createNode<BTNodeSequence>(seq_disparo,seq_carga);
        // Rama izquierda, deambular hasta que vea al jugador
        auto* node_wander = &tree.createNode<BTActionWander>();
        auto* node_percive = &tree.createNode<BTConditionPercivePlayer>();
        auto* aborto = &tree.createNode<BTNodeAbort>(node_percive, node_wander);

        tree.createNode<BTNodeSelector>(aborto, seq_central,seq_bite);
        return {key.id,key.gen};

    }

    // -------------------------------------------------
    // Crea un BT de takoyaki en el slotmap y devuelve la key
    // -------------------------------------------------
    Key_t createTakoBT(std::vector<Point3D_t> l){

        // Crear el arbol arbolado
        auto key = BTcontainer_.push_back(BehaviourTree{});

        // Recuperar el arbol para modificarlo
        BehaviourTree& tree = BTcontainer_[key];

        // Crear el arbol arbolado
        //nodo disparar
        auto* shoot_node = &tree.createNode<BTActionShoot>();
        // nodo puedo disparar
        auto* cansn = &tree.createNode<BTConditionCanShoot>();
        // nodo apuntar
        auto* node_mirar = &tree.createNode<BTActionFace>(6.f);
        // nodo selecuencia
        auto* secuencia_disparo = &tree.createNode<BTNodeSequence>(node_mirar,cansn,shoot_node);

        // Nodo huir
        auto* fn = &tree.createNode<BTActionFlee>();
        // Nodo timeout
        auto* time = &tree.createNode<BTNodeTimeout>(fn,2.f);
        // Nodo perseguir
        auto* npersue = &tree.createNode<BTActionPersue>();
        // Nodo toofar
        auto* nfar = &tree.createNode<BTConditionTooFar>();
        // Nodo secuencia aprox
        auto* secuencia_persue = &tree.createNode<BTNodeSequence>(nfar,npersue);
        // Nodo safezone
        auto* imsafe = &tree.createNode<BTConditionInSafeZone>();
        // Nodo selector izquierdo
        auto* selec2 = &tree.createNode<BTNodeSelector>(imsafe,secuencia_persue,time);

        // Nodo SECUENCIA izquierdo
        auto* seq = &tree.createNode<BTNodeSequence>(selec2,secuencia_disparo);
        
        // Nodo wander
        auto* wandern = &tree.createNode<BTActionWander>(); 
        // Nodo timeout
        auto* timeout2 = &tree.createNode<BTNodeTimeout>(wandern, 5.f); 

        // Nodo inverter
        auto* inverter = &tree.createNode<BTNodeInverter>(timeout2); 
        // Nodo investigar
        auto* seekn = &tree.createNode<BTActionSeek>(); 
        // Nodo condicion oigo algo
        auto* hearn = &tree.createNode<BTConditionHearSomething>();
        // Nodo sequiencia investgar
        auto* investigar = &tree.createNode<BTNodeSequence>(hearn, seekn, inverter);
        // Nodo veo al jugador
        auto* sn2 = &tree.createNode<BTConditionSeePlayer>();

        // Nodo aborto
        auto* aborto2 = &tree.createNode<BTNodeAbort>(sn2,investigar);
        // Nodo patrullas
        
        auto* pn = &tree.createNode<BTActionPatrol>(l);
        // Nodo veo al jugador
        auto* sn = &tree.createNode<BTConditionPercivePlayer>();

        // Nodo aborto
        auto* aborto = &tree.createNode<BTNodeAbort>(sn,pn);

        tree.createNode<BTNodeSelector>(aborto,aborto2,seq);
        // Devolver la clave de acceso al arbol
        return {key.id,key.gen};
    }

    void erase(Key_t key) noexcept { BTcontainer_.erase({key.id,key.gen}); }
    BehaviourTree& operator[](Key_t key)  noexcept { return BTcontainer_[ {key.id,key.gen} ]; }

private:
    Container_t BTcontainer_;


};