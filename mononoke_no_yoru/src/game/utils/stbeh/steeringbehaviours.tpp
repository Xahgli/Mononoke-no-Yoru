#include "steeringbehaviours.hpp"
#include "../../cmps/physics.hpp"
#include "../../cmps/navmesh.hpp"
#include "../point3d.hpp"
#include "../../types.hpp"
#include "../vec3d.hpp"
#include <cmath>
#include <algorithm>
#include <iostream>
#include <array>
#include <random>

namespace STBEH {


    float
    calculatePointDistance(Point3D_t const& target, Point3D_t const& origin) {
        float dx { target.x - origin.x };
        float dz { target.z - origin.z };
        return  std::sqrt(dx*dx + dz*dz);
    }


    float
    randomBinominal() { 
        // Crear un generador de números aleatorios
        std::random_device rd;  // Entropía inicial
        std::mt19937 gen(rd()); // Generador Mersenne Twister

        // Distribución uniforme entre 0.0 y 1.0
        std::uniform_real_distribution<float> dis(0.0, 1.0);

        // Generar un número aleatorio
        return dis(gen) - dis(gen);
    }

    void
    adjustAnglePiMinusPi(float& angle) {
        while ( angle >  std::numbers::pi ) angle -= 2*std::numbers::pi ;
        while ( angle < -std::numbers::pi ) angle += 2*std::numbers::pi;
    }

    bool detectAABBAABB(const CCollider& c1, vec3D<float> const pos, vec3D<float> const size) {
        return (c1.worldPosition.x() - c1.size.x() / 2.f <= pos.x() + size.x() / 2.f &&
                c1.worldPosition.x() + c1.size.x() / 2.f >= pos.x() - size.x() / 2.f &&
                c1.worldPosition.y() - c1.size.y() / 2.f <= pos.y() + size.y() / 2.f &&
                c1.worldPosition.y() + c1.size.y() / 2.f >= pos.y() - size.y() / 2.f &&
                c1.worldPosition.z() - c1.size.z() / 2.f <= pos.z() + size.z() / 2.f &&
                c1.worldPosition.z() + c1.size.z() / 2.f >= pos.z() - size.z() / 2.f);
    }

    Point3D_t newValidFleeTarget(CPhysics const& phy, Point3D_t const& enemy, LevelManager& LM, vec3D<float> colliderSize, float fleeDistance, float groundCheckDistance) {

        vec3D<float> enemyPos{ enemy.x, enemy.y, enemy.z };
        vec3D<float> playerPos{ phy.position.x(), phy.position.y(), phy.position.z() };

        // Dirección de huida
        vec3D<float> fleeDir = (playerPos - enemyPos).normalized();

        auto navmesh = LM.getSinglentonCMP<CNavMesh>();

        // Distancias a comprobar
        std::array<float, 4> testDistances = { fleeDistance, fleeDistance / 2.f, fleeDistance / 4.f, fleeDistance / 8.f };

        for (float dist : testDistances) {
            vec3D<float> testPoint = enemyPos + (fleeDir * dist);
            Point3D_t testVertex = { testPoint.x(), testPoint.y(), testPoint.z() };
            Polygon* testPoly = navmesh.findContainingPolygon(testVertex);

            if (!testPoly) {
                //std::cout << "Distancia fallida: " << dist << std::endl;
                return Point3D_t{};  // Si falla cualquiera, se aborta
            }
        }

        // Si todas las comprobaciones son válidas, devolver el punto más lejano
        vec3D<float> finalCandidate = enemyPos + (fleeDir * fleeDistance);
        //std::cout << "CANDIDATO VÁLIDO TRAS LAS 3 COMPROBACIONES" << std::endl;
        return Point3D_t{ finalCandidate.x(), finalCandidate.y(), finalCandidate.z() };
    }



    STBEH::Steer_t
    velocity_match(CPhysics const& phy, float const target_v, float const time2arrive) {
        STBEH::Steer_t steering;

        auto acceleracion { ( target_v - phy.v_linear ) / time2arrive };
        steering.lineal = std::clamp(acceleracion , -phy.kMaxAlin, phy.kMaxAlin);

        return steering;

    }


    STBEH::Steer_t
    align(CPhysics const& phy, float const target_orientation, float const time2arrive) {
        STBEH::Steer_t steering;

        // Adjust angular distance
        float angular_distance { target_orientation - phy.orientation };
        adjustAnglePiMinusPi(angular_distance);

        // Adjusted angular velocity
        auto angular_velocity { angular_distance / time2arrive };
        // KINEMATIC
        steering.angular = std::clamp( angular_velocity, - phy.KMaxVAng, phy.KMaxVAng);

        return steering;
    }

    STBEH::Steer_t
    face(CPhysics const& phy, Point3D_t target, float const time2arrive) {
        // Distancia al objetivo
        float distancex { target.x - phy.position.x() };
        float distancez { target.z - phy.position.z() };
        float target_orientation { std::atan2f(distancez, distancex) };
        if ( target_orientation < 0 ) target_orientation += 2*std::numbers::pi;

        // Target angular velocity
        return align(phy, target_orientation, time2arrive);
        
    }


    STBEH::Steer_t
    seek(CPhysics const& phy, Point3D_t const& target, float const time2arrive )  {
        STBEH::Steer_t steering;

        // Face the target
        auto angular_st { face(phy, target, time2arrive) };
        steering.angular = std::clamp(angular_st.angular, -phy.KMaxVAng, phy.KMaxVAng);

        // Calcular la acceleracion lineal basandonos en la distancia angular
        float angular_velocity_size {std::fabs( phy.v_angular) };
        float acceleration          { phy.KMaxVLin / (1 + angular_velocity_size) }; 
        steering.lineal = std::clamp( acceleration / time2arrive, -phy.kMaxAlin, phy.kMaxAlin);

        return steering;
    }


    STBEH::Steer_t
    flee(CPhysics const& phy, Point3D_t const& enemy, float const time2arrive, LevelManager& LM, vec3D<float> colliderSize)  {

        Point3D_t target = newValidFleeTarget(phy, enemy, LM, colliderSize, 16.f, 5.f);
        if ( target == Point3D_t{}) return STBEH::Steer_t{};
        return seek(phy, target, time2arrive);

    }

    STBEH::Steer_t
    persue(CPhysics const& phyPursuer, CPhysics const& phyTarget, float const time2arrive )  {

        auto distance = calculatePointDistance( { phyTarget.position.x(),phyTarget.position.y(),phyTarget.position.z() }, {  phyPursuer.position.x(),phyPursuer.position.y(),phyPursuer.position.z() });
        auto minimaltime { distance / phyPursuer.KMaxVLin };
        Point3D_t predicted_target {
                phyTarget.position.x() + phyTarget.velocitys.x() + minimaltime
            ,   phyTarget.position.y() + phyTarget.velocitys.y() + minimaltime
            ,   phyTarget.position.z() + phyTarget.velocitys.z() + minimaltime
        };

        return seek(phyPursuer, predicted_target, time2arrive);
    }

    constexpr float minDist {12.f};

    STBEH::Steer_t
    avoid(CPhysics const& phyPursuer, CPhysics const& phyTarget, float const time2arrive ) {
        // Lo contrario a persue, debemos huir de la posicion a en la que estara el objetico
        auto distance = calculatePointDistance( { phyTarget.position.x(),phyTarget.position.y(),phyTarget.position.z() }, {  phyPursuer.position.x(),phyPursuer.position.y(),phyPursuer.position.z() });
        // Si esta demasiado cerca hacemos directamente flee, para evitar que se de la vuelta completamente
        //if( distance <= minDist) return flee(phyPursuer,{phyTarget.position.x(),phyTarget.position.y(),phyTarget.position.z()}, time2arrive);

        auto minimaltime { distance / phyPursuer.KMaxVLin };
        Point3D_t predicted_target {
                phyTarget.position.x() + phyTarget.velocitys.x() + minimaltime
            ,   phyTarget.position.y() + phyTarget.velocitys.y() + minimaltime
            ,   phyTarget.position.z() + phyTarget.velocitys.z() + minimaltime
        };

        // Calcular direccion contraria
        predicted_target  = { 2*phyPursuer.position.x() - predicted_target.x, predicted_target.y, 2*phyPursuer.position.z() - predicted_target.z  };
        return seek(phyPursuer, predicted_target, time2arrive);
    }

    STBEH::Steer_t
    arrive(CPhysics const& phy, Point3D_t const& target, float const time2arrive, float const arrivalRadius )  {
        // Distancia al objetivo
        float tdist { calculatePointDistance(target, {phy.position.x(), phy.position.y(), phy.position.z() }) };
        //Comprobar si ha llegado
        if ( tdist < arrivalRadius)
            return {};

        //Encarame al punto
        STBEH::Steer_t ang_steer { face(phy, target, time2arrive) };

        // Acercarme al punto, pero con una velocidad que frene al llegar
        auto tvelocity = std::clamp(tdist / time2arrive, -phy.KMaxVLin, phy.KMaxVLin);
        auto lin_steer { velocity_match(phy, tvelocity, time2arrive) };

        return { lin_steer.lineal, ang_steer.angular };
        

    }

    STBEH::Steer_t
    wandering(CPhysics const& phy, WanderState& state, float deltaTime) {
        // Reducir el tiempo hasta el próximo cambio
        state.timeUntilChange -= deltaTime;

        // Si es hora de cambiar dirección
        if (state.timeUntilChange <= 0.0f) {
            // Generar un nuevo objetivo de orientación (sin cambios bruscos)
            state.targetOrientation = randomBinominal() * phy.KMaxVAng * 0.5f;

            // Tiempo aleatorio hasta el siguiente cambio (entre 0.5s y 2s)
            state.timeUntilChange = 0.5f + static_cast<float>(rand()) / RAND_MAX * 1.5f;
        }

        // Suavizar el cambio de velocidad angular
        float angularVelocity = lerp(phy.v_angular, state.targetOrientation, deltaTime * 2.0f);

        // Hacer que el agente se mueva en ráfagas cortas
        float moveFactor = (state.timeUntilChange > 0.3f) ? 1.0f : 0.0f; // Se detiene brevemente
        float acceleration = moveFactor * phy.KMaxVLin * phy.orientation;

        return { acceleration, angularVelocity };
    }





};