#include <vector>
#include <queue>
#include <cmath>
#include <limits>
#include <unordered_map>
#include <cstring>
#include "pathfinding.h"

    void PathfindingSystem::update(LevelManager& LM) {
        auto player = LM.getEntityByTag<TPlayer>();
        auto playerPhy = LM.getComponent<CPhysics>(player);
        auto navmesh = LM.getSinglentonCMP<CNavMesh>();

        Point3D_t playerPos{ playerPhy.position.x(), playerPhy.position.y(), playerPhy.position.z() };
        Polygon* playerPolygon = navmesh.findContainingPolygon(playerPos);
        if (!playerPolygon) {
            //std::cout << "[DEBUG] No se encontró polígono contenedor para el jugador en (" << playerPos.x << ", " << playerPos.y << ", " << playerPos.z << ")\n";
            return;
        } else {
            //std::cout << "[DEBUG] Polígono del jugador: " << playerPolygon << " | Centro: (" << playerPolygon->center.x << ", " << playerPolygon->center.y << ", " << playerPolygon->center.z << ")\n";
        }

        LM.foreach<SCMPs, STAGs>([&](Entity&, CPathfinder& cpf, CPhysics& phy, AIComponent& ai) {
            Point3D_t enemyPos{ phy.position.x(), phy.position.y(), phy.position.z() };
            Polygon* enemyPolygon = navmesh.findContainingPolygon(enemyPos);

            if (!enemyPolygon || playerPolygon->level != cpf.level) {
                return;
            }

            if (std::strcmp(ai.debug.action, "Patrol") == 0) {
                
                if (ai.path.amIEmpty()) return;

                // Si no hay path o se ha alcanzado el destino anterior, elige un nuevo destino aleatorio
                if (cpf.path.empty() || cpf.achieved) {
                    // Elegir un punto aleatorio diferente al último destino
                    int randomIndex;
                    do {
                        randomIndex = std::rand() % ai.path.m_waypoints.size();
                    } while (randomIndex == cpf.lastPatrolIndex && ai.path.m_waypoints.size() > 1); // evita repetición si hay más de 1

                    cpf.lastPatrolIndex = randomIndex; // actualiza el índice anterior

                    const Point3D_t& patrolTarget = ai.path.m_waypoints[randomIndex];
    
                    //std::cout << "\n[DEBUG] Patrol target:    X:    "   << patrolTarget.x << "  Y:  " << patrolTarget.y << "    Z:  " << patrolTarget.z << std::endl;

                    Polygon* patrolTargetPoly = navmesh.findContainingPolygon(patrolTarget);
                    if (!patrolTargetPoly || patrolTargetPoly->level != cpf.level) return;

                    // Calcular nuevo path
                    cpf.currentPosition = enemyPolygon;
                    cpf.target = patrolTargetPoly;
                    cpf.path = aStarPathfinding(enemyPolygon, patrolTargetPoly, navmesh);
                    if (!cpf.path.empty()) {
                        cpf.path.push_back(patrolTarget);
                    }
                    cpf.currentPathIndex = 0;
                    cpf.achieved = false;

                    if (cpf.path.empty()) return; // no se encontró camino
                }

                // Si hay path y aún no ha sido alcanzado
                if (!cpf.path.empty() && !cpf.achieved) {
                    Point3D_t nextPoint = cpf.path[cpf.currentPathIndex];
                    Polygon* nextPolygon = navmesh.findContainingPolygon(nextPoint);
                    
                    float dx = nextPoint.x - enemyPos.x;
                    float dz = nextPoint.z - enemyPos.z;
                    float distSq = dx * dx + dz * dz;

                    if (nextPolygon == enemyPolygon && distSq <= 1.5f) { // umbral más permisivo pero seguro
                        cpf.currentPathIndex++;
                        if (cpf.currentPathIndex >= cpf.path.size()) {
                            cpf.achieved = true;
                            cpf.path.clear();
                        }
                    }

                    /*
                    if (cpf.path.empty()) {
                        std::cout << "[DEBUG] ❌ No se pudo calcular un camino entre polígonos\n";
                    } else {
                        std::cout << "[DEBUG] ✅ Camino calculado exitosamente. Tamaño: " << cpf.path.size() << "\n";
                        for (size_t i = 0; i < cpf.path.size(); ++i) {
                            Point3D_t p = cpf.path[i];
                            std::cout << "  Paso " << i << " Centro: (" << p.x << ", " << p.y << ", " << p.z << ")\n";
                        }
                    }
                    */
                }
                return; 
                
            }
        });
    }

    float PathfindingSystem::distanceBetweenPolygons(const Polygon* a, const Polygon* b) {
        float dx = a->center.x - b->center.x;
        float dz = a->center.z - b->center.z;
        return std::sqrt(dx*dx + dz*dz);
    }

    std::vector<Point3D_t> PathfindingSystem::aStarPathfinding(Polygon* start, Polygon* goal, CNavMesh& navmesh) {
        //std::cout << "\n[DEBUG][A*] Buscando camino de " << start << " → " << goal << "\n";

        if (!start || !goal) {
            //std::cout << "[ERROR] Polígono de inicio o destino es NULL.\n";
            return {};
        }

        if (start == goal) {
            //std::cout << "[DEBUG][A*] Start == Goal, retornando camino directo.\n";
            return { start->center };
        }

        std::priority_queue<Node*, std::vector<Node*>, NodeComparator> openSet;
        std::unordered_map<Polygon*, std::unique_ptr<Node>> allNodes;
        std::unordered_map<Polygon*, bool> closedSet;

        auto getNode = [&](Polygon* poly) -> Node* {
            auto& ptr = allNodes[poly];
            if (!ptr) {
                ptr = std::make_unique<Node>(Node{ poly, std::numeric_limits<float>::max(), 0.0f, std::numeric_limits<float>::max(), nullptr });
            }
            return ptr.get();
        };


        Node* startNode = getNode(start);
        startNode->gCost = 0.0f;
        startNode->hCost = distanceBetweenPolygons(start, goal);
        startNode->fCost = startNode->gCost + startNode->hCost;
        openSet.push(startNode);

        int iterCount = 0;

        while (!openSet.empty()) {
            iterCount++;
            Node* current = openSet.top();
            openSet.pop();

            //std::cout << "[DEBUG][A*] Iteración " << iterCount << " → Evaluando nodo: " << current->polygon << " Centro: (" << current->polygon->center.x << ", " << current->polygon->center.y << ", " << current->polygon->center.z << ") " << "F: " << current->fCost << "\n";

            if (closedSet[current->polygon]) {
                //std::cout << "[DEBUG][A*] Nodo ya cerrado: " << current->polygon << "\n";
                continue;
            }

            closedSet[current->polygon] = true;

            if (current->polygon == goal) {
                //std::cout << "[DEBUG][A*] ¡Nodo objetivo alcanzado!\n";
                std::vector<Point3D_t> path;
                for (Node* node = current; node != nullptr; node = node->parent) {
                    path.push_back(node->polygon->center);
                }
                std::reverse(path.begin(), path.end());

                return path;
            }

            for (int neighborIndex : current->polygon->neighbors) {
                if (neighborIndex == -1) continue;

                Polygon* neighbor = &navmesh.polygons[neighborIndex];
                //std::cout << "  [DEBUG][A*] → Vecino: " << neighbor << " Centro: (" << neighbor->center.x << ", " << neighbor->center.y << ", " << neighbor->center.z << ")\n";

                if (closedSet[neighbor]) {
                    //std::cout << "    [DEBUG][A*] Vecino ya cerrado. Saltando.\n";
                    continue;
                }

                float tentativeG = current->gCost + distanceBetweenPolygons(current->polygon, neighbor);
                Node* neighborNode = getNode(neighbor);

                if (tentativeG < neighborNode->gCost) {
                    neighborNode->parent = current;
                    neighborNode->gCost = tentativeG;
                    neighborNode->hCost = distanceBetweenPolygons(neighbor, goal);
                    neighborNode->fCost = neighborNode->gCost + neighborNode->hCost;

                    //std::cout << "    [DEBUG][A*] Vecino actualizado. G: " << neighborNode->gCost << " H: " << neighborNode->hCost << " F: " << neighborNode->fCost << "\n";

                    openSet.push(neighborNode);
                } else {
                    //std::cout << "    [DEBUG][A*] Vecino no mejora el coste actual. G actual: " << neighborNode->gCost << " Tentativo: " << tentativeG << "\n";
                }
            }
        }
        return {};
    }




