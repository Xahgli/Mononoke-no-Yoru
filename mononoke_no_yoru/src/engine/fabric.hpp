#pragma once

#include "../game/types.hpp"
#include <engine/render/facadeMan.hpp>
#include <cmath>
#include <unordered_map>
#include <random>
#include <engine/aiman.hpp>
#include <game/utils/colisions/collisionmath.hpp>
// Para leer los JSON
#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>
#include <filesystem> // C++17
#include <string>



// --------------------------------------------------------------------------------------------------
// Clase que implementa el patron de fabrica de entidades, añadir metodos para cada tipo de entidad concreta
// --------------------------------------------------------------------------------------------------




struct Fabrica {
    static constexpr vec3D<int> NEGRO {0, 0, 0};
    static constexpr vec3D<int> VERDE {0, 228, 48};
    static constexpr vec3D<int> TURQUESA {0, 228, 200};
    static constexpr vec3D<int> LILA {200, 122, 255};
    static constexpr vec3D<int> ROSA {255, 122, 195};
    static constexpr vec3D<int> TARONJA {255, 161, 0};
    static constexpr vec3D<int> AMARILLO {253, 249, 0};
    static constexpr vec3D<int> MARRON {82, 73, 11};
    static constexpr vec3D<int> AZUL_t { 0, 0 , 255};
    static constexpr vec3D<int> ROJO_t { 255, 0 , 0};
    static constexpr vec3D<int> AMARILLO_t { 255, 255, 0};  

    int lastDoor{0};

    using json = nlohmann::json;

    Fabrica(LevelManager& l, FacadeMan& fm) : LM(l), FM(fm) { }

    void loadLevel(const char* path, AIManager& AIM) {

    std::ifstream file(path);

    json data = json::parse(file);

    // Crear al jugador con los datos del JSON
    createPlayer(data["player"]);
    // Crear los enemigos desde el JSON
    createEnemys(data["enemys"],AIM);
    // Crear los colliders desde el JSON
    createColliders(data["colliders"]);
    // Crear los objectos desde el JSON
    createObjects(data["objects"]);
    // Crear los onlyRender desde el JSON
    createWorld();
    // Crear los onlyRender desde el JSON
    createRenders(data["render_only"]);
    // Crear laz luces desde el JSON
    createLights(data["lights"]);
    // Crear los NPCs desde el JSON
    DEBUG_LOG("Creando NPCs...");
    createNPCs(data["npcs"]);
    // Crear laz luces desde el JSON
    DEBUG_LOG("Creando navmesh...");
    createNavmesh(data["navmesh"]);

/*
    auto nm = LM.getSinglentonCMP<CNavMesh>();


    std::cout << "===== INICIO DEBUG NAVMESH =====" << std::endl;

    // 1. Verificar vértices
    std::cout << "\n[VERTICES] Total: " << nm.vertices.size() << std::endl;
    for (size_t i = 0; i < nm.vertices.size(); ++i) {
        auto& v = nm.vertices[i];
        std::cout << " - Vértice " << i << ": (" << v.x << ", " << v.y << ", " << v.z << ")" << std::endl;
    }

    // 2. Verificar polígonos
    std::cout << "\n[POLIGONOS] Total: " << nm.polygons.size() << std::endl;
    for (size_t i = 0; i < nm.polygons.size(); ++i) {
        auto& p = nm.polygons[i];
        std::cout << "\nPolígono " << i << " (Nivel " << p.level << "):" << std::endl;
        
        // a) Vértices
        std::cout << " - Vértices: ";
        for (int j = 0; j < 3; ++j) {
            if (p.vertices[j] >= nm.vertices.size()) {
                std::cerr << "\nERROR: Vértice " << p.vertices[j] << " no existe!" << std::endl;
            }
            std::cout << p.vertices[j] << " ";
        }
        
        // b) Centro
        std::cout << "\n - Centro: (" << p.center.x << ", " << p.center.y << ", " << p.center.z << ")" << std::endl;
        
        // c) Vecinos
        std::cout << " - Vecinos: ";
        for (int j = 0; j < 3; ++j) {
            // En la sección de vecinos:
            if (p.neighbors[j] != -1) {
                size_t vecinoIdx = p.neighbors[j];
                std::cout << vecinoIdx << " (Nivel " << nm.polygons[vecinoIdx].level << ") ";
            } else {
                std::cout << "NULL ";
            }
        }
        std::cout << std::endl;
    }


    // 3. Verificar aristas y conexiones
    std::unordered_map<Edge, std::vector<Polygon*>, EdgeHasher> edge_debug;
    for (auto& p : nm.polygons) {
        for (int i = 0; i < 3; ++i) {
            int a = p.vertices[i];
            int b = p.vertices[(i + 1) % 3];
            Edge e(a, b);
            edge_debug[e].push_back(&p);
        }
    }

    std::cout << "\n[ARISTAS] Total: " << edge_debug.size() << std::endl;
    for (auto& entry : edge_debug) {
        Edge e = entry.first;
        auto& polygons = entry.second;
        
        std::cout << "\nArista (" << e.a << " -> " << e.b << "):" << std::endl;
        std::cout << " - Compartida por " << polygons.size() << " polígonos:" << std::endl;
        
        for (auto* p : polygons) {
            size_t idx = p - &nm.polygons[0];
            std::cout << "   - Polígono " << idx << " (Nivel " << p->level << ")" << std::endl;
        }
        
        if (polygons.size() > 2) {
            std::cerr << "ERROR: Arista compartida por más de 2 polígonos!" << std::endl;
        } else if (polygons.size() == 1) {
            std::cout << "   >> Es un borde del navmesh." << std::endl;
        }
    }

    size_t totalVecinos = 0;
    for (auto& p : nm.polygons) {
        for (int j = 0; j < 3; ++j) {
            if (p.neighbors[j] != -1)
                ++totalVecinos;
        }
    }
    std::cout << "\nTotal de vecinos definidos (≠ -1): " << totalVecinos << std::endl;


    // 4. Verificar bidireccionalidad de vecinos
    std::cout << "\n[VERIFICANDO BIDIRECCIONALIDAD]" << std::endl;
    int errores = 0;

    for (size_t i = 0; i < nm.polygons.size(); ++i) {
        auto& poly = nm.polygons[i];

        // Verificar vecinos duplicados
        std::unordered_set<int> vecinoSet;
        for (int j = 0; j < 3; ++j) {
            int vecino = poly.neighbors[j];
            if (vecino != -1) {
                if (!vecinoSet.insert(vecino).second) {
                    std::cerr << "ERROR: Polígono " << i << " tiene vecino duplicado: " << vecino << std::endl;
                    ++errores;
                }
            }
        }

        // Verificar bidireccionalidad
        for (int j = 0; j < 3; ++j) {
            int vecinoIdx = poly.neighbors[j];
            if (vecinoIdx == -1) continue;

            if (vecinoIdx < 0 || vecinoIdx >= (int)nm.polygons.size()) {
                std::cerr << "ERROR: Polígono " << i << " tiene índice de vecino inválido: " << vecinoIdx << std::endl;
                ++errores;
                continue;
            }

            auto& vecino = nm.polygons[vecinoIdx];
            bool encontrado = false;
            for (int k = 0; k < 3; ++k) {
                if (vecino.neighbors[k] == (int)i) {
                    encontrado = true;
                    break;
                }
            }

            if (!encontrado) {
                std::cerr << "ERROR: Conexión NO bidireccional! Polígono " << i
                        << " -> " << vecinoIdx << " (pero no al revés)" << std::endl;
                ++errores;
            }
        }
    }

    if (errores == 0) {
        std::cout << "Todas las conexiones son bidireccionales y sin duplicados." << std::endl;
    } else {
        std::cerr << "Se detectaron " << errores << " errores de conectividad o duplicación." << std::endl;
    }



    std::cout << "\n===== FIN DEBUG NAVMESH =====" << std::endl;

*/

    }

    void createWorld(){
        Entity& world = LM.createEntity();
        LM.addTag<TWorld>(world);
        auto& cs = LM.addComponent<CSound>(world);
        cs.addSound("Ambientes/ambiente");
        cs.addSound("Musica/musica");
        cs.getSoundData("Ambientes/ambiente").shouldPlay = true;
        cs.getSoundData("Musica/musica").shouldPlay = true;
    
    }

    void createRenders( json const& data ) {
        if( data.is_null() ) return;

        std::vector<json> renders = data.get<std::vector<json>>();

        for (auto const& render : renders) {
            //----------------------------------------------------------------------
            // Leer los datos del JSON
            //----------------------------------------------------------------------   

            // Posicion incial
            vec3D<float> pos { render["x"], render["y"], render["z"] };        

            // Tipo de ObjectType
            std::string p = render["name"];
            std::string t = render["textures"][0];
            // Get player model
            auto mod = FM.getModelPath(p);
            auto text = FM.getTextPath(t);
            // Load model and texture
            auto modI = FM.getFacade()->getModel(mod,text);

            auto e = LM.createEmptyEntity();
            LM.addComponent<CPhysics>(e,CPhysics{.position=pos, .orientation=std::numbers::pi});
            LM.addComponent<CRender>(e,CRender{ 1.f, 1.f, 1.f,100 , 0 , 123, 255, RenderObjectType::MODEL_3D, modI} );
            LM.getStack().push(e);
        }
    }

    void createObjects( json const& data ) {
        if( data.is_null() || data.empty()) return;

        std::vector<json> objects = data.get<std::vector<json>>();

        for (auto const& object : objects) {
            int type = object["type"];
            switch (type)
            {
            case 0:
                createWall(object, TARONJA, true);
                break;
            case 1:
                createPushCube(object);
                break;
            case 2:
                createInterruptorGolpear(object, ROSA, LILA, lastDoor);
                break;
            case 3:
                createInterruptor(object, TURQUESA, VERDE, lastDoor);
                break;
            case 4:
                createPlacaPresion(object, LILA, ROSA, lastDoor);
                break;
            case 5:
                createChest(object);
                break;
            case 6:
                crateLockedDoor(object, AMARILLO);
                break;
            case 7:
                //asereje
                break;
            case 8:
                createDoor(object, AMARILLO);
                break;
            case 9:
                createDestruible(object, MARRON);
                break;
            case 10:
                createSign(object, MARRON);
            default:
                break;
            }
        }
    }

    void createColliders( json const& data ) {
        if( data.is_null() ) return;

        std::vector<json> colliders = data.get<std::vector<json>>();

        for (auto const& collider : colliders) {
            int type = collider["type"];
            switch (type)
            {
            case 0:
                createWall(collider, TARONJA);
                break;
            case 1:
                creatFloor(collider, NEGRO);
                break;
            case 2:
                createDeadZone(collider);
                break;
            case 3:
                createCamZone(collider);
                break;
            case 4:
                createTriggerZone(collider);
                break;

            default:
                break;
            }
        }
    }

    void createEnemys( json const& data, AIManager& AIM ) {
        if( data.is_null() ) return;

        std::vector<json> enemys = data.get<std::vector<json>>();

        for (auto const& enemy : enemys) {
            int type = enemy["type"];
            switch (type)
            {
            case 0:
                createTakoyaki(enemy, AIM);
                break;
            case 1:
                createBounceEnemy(enemy);
                break;
            case 2:
                createUshiOni(enemy,AIM);
                break;
            
            default:
                break;
            }
        }
        
    }

    void createUshiOni( json const& data, AIManager& AIM ) {
        //----------------------------------------------------------------------
        // Leer los datos del JSON
        //----------------------------------------------------------------------   

        // Posicion incial
        vec3D<float> pos { data["x"], data["y"], data["z"] };
        float Vmax = data["vMax"];
        int maxL = data["maxLife"];
        float ori = data["orien_y"];


        // Altura, ancho, largo
        float scale = 5.f; 

        float w = data["width"];   
        float h = data["height"];   
        float l = data["length"];  
        w *= scale;
        h *= scale;
        l *= scale;
        // Vision
        float fov = data["fov"];
        float visionD = data["visionDist"];

        // AI data
        float arrivalRad = data["arrivalRad"];
        float time2A = data["time2A"];
        float percepT = data["percepT"];
        float safeDist = data["safeDist"];
        float radioDist = data["radioDist"];

        float cc = data["CC"];
        float biteCC = data["CC2"];

        
        auto ushi = LM.createEmptyEntity();
        LM.addComponent<CPhysics>(ushi,CPhysics{.position=pos , .orientation=ori, .KMaxVLin = Vmax, .mass=1000.f});

        // Get Ushi model
        auto mod = FM.getModelPath("ushi_oni");
        auto text = FM.getTextPath("ushi_oni");
        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text);
        // Set model info
        LM.addComponent<CRender>(ushi, scale, scale, scale, 0, 0, 0, 255,RenderObjectType::MODEL_3D, modI);     
        // La araña necesita un OBB
        LM.addComponent<CCollider>(ushi, CCollider{.type=CCollider::Type::OBB,  .size={w,h,20.8f}, .offset={-2.5f,0,0}, .bug_color=ROJO_t, .alpha=150 });
        LM.addComponent<CPerception>(ushi, CPerception{.r=200, .fov=fov, .visionDistance=visionD, .type= visionTypes::VISION_CONE });
        LM.addComponent<CHealth>(ushi, CHealth{ .health=maxL, .hMax=maxL});
        LM.addComponent<CState>(ushi, CState{});
        auto& cd = LM.addComponent<CCooldown>(ushi, CCooldown{}); 
        cd[CooldownType::Shoot].cooldownTime = cc;
        cd[CooldownType::Bscattack].cooldownTime = biteCC;
        auto& cse = LM.addComponent<CSound>(ushi);
        cse.addSound("Jugador/impactoAtaques");
        cse.addSound("Enemigo/enemigoVoz");
        cse.getSoundData("Enemigo/enemigoVoz").shouldPlay = true;
        // Añadir el componenete de IA con el arbol creado
        LM.addComponent<AIComponent>(ushi,AIComponent{.arrivalRadius=arrivalRad, .time2arrive=time2A, .perception_time=percepT, .BTId=AIM.createUshiBT( LM ) , .safe_distance = safeDist , .radio_distance = radioDist});
        LM.addTag<TEnemy>(ushi);
        LM.addTag<TSpyder>(ushi);
        LM.addTag<TGravityAffected>(ushi);
        LM.addTag<TActiveCollider>(ushi);
        LM.addTag<TPassiveCollider>(ushi);
        LM.getStack().push(ushi);
    }

    void createCamZone( json const& data) {
        vec3D<float> pos { data["x"], data["y"], data["z"] };

        // Altura, ancho, largo
        float w = data["width"];   
        float h = data["height"];   
        float l = data["length"]; 

        CCollider cc {.type=CCollider::Type::AABB, .worldPosition=pos, .size={w, h, l}, .offset{0,0,0}, .bug_color=AZUL_t, .alpha=120};

        auto& camMovement = LM.createEntity(); 
        LM.addComponent<CPhysics>(camMovement, CPhysics{.position=pos, .orientation=0});  

        LM.addComponent<CCollider>(camMovement,cc ); 
        LM.addTag<TCamCollider>(camMovement); 
        LM.addTag<TPassiveCollider>(camMovement);
    }

    void createTriggerZone( json const& data ) {
        //----------------------------------------------------------------------
         // Leer los datos del JSON
         //----------------------------------------------------------------------   
         // Posicion incial
         vec3D<float> pos { data["x"], data["y"], data["z"] };
 
         // Altura, ancho, largo
         float w = data["width"];   
         float h = data["height"];   
         float l = data["length"]; 
 
         // Rotacion en Y
         float orientation = data["orien_y"];
         std::size_t scene_index = data["scene"];
 
         CCollider cc {.type=CCollider::Type::AABB, .worldPosition=pos, .size={w, h, l}, .offset{0,0,0}, .bug_color=ROJO_t, .alpha=120};
         cc.isTrigger = true;

         auto& wall = LM.createEntity(); 
         LM.addComponent<CPhysics>(wall, CPhysics{.position=pos, .orientation=orientation});  
         LM.addComponent<CTrigger>(wall, CTrigger{.onEnter=[this,scene_index](){ 
             LM.emit<ChangeSceneEvent>(ChangeSceneEvent{scene_index}, EventScope::GLOBAL);
         }});

         LM.addComponent<CCollider>(wall,cc );  
         LM.addTag<TPassiveCollider>(wall);
     }

    void createDeadZone( json const& data ) {
       //----------------------------------------------------------------------
        // Leer los datos del JSON
        //----------------------------------------------------------------------   
        // Posicion incial
        vec3D<float> pos { data["x"], data["y"], data["z"] };

        // Altura, ancho, largo
        float w = data["width"];   
        float h = data["height"];   
        float l = data["length"]; 

        // Rotacion en Y
        float orientation = data["orien_y"];

        CCollider cc {.type=CCollider::Type::AABB, .worldPosition=pos, .size={w, h, l}, .offset{0,0,0}, .bug_color=ROJO_t, .alpha=120};
        cc.isTrigger = true;
        if (orientation != 0) {
            cc.type = CCollider::Type::OBB;
            CCollider::OBB obb{};
            obb.Yrotation = orientation;
            // Calcular los ejes rotados
            obb.axes[0] = {std::cos(orientation), 0, std::sin(orientation)}; // Eje X rotado
            obb.axes[1] = {0, 1, 0};                                     // Eje Y fijo (no rota)
            obb.axes[2] = {-std::sin(orientation), 0, std::cos(orientation)}; // Eje Z rotado
            
            // Normalizar los ejes
            obb.axes[0] = obb.axes[0].normalized();
            obb.axes[1] = obb.axes[1].normalized();
            obb.axes[2] = obb.axes[2].normalized();

            // Precálculo de los vértices
            obb.vertices[0] = cc.worldPosition + (obb.axes[0] * (w / 2)) + (obb.axes[1] * (h / 2)) + (obb.axes[2] * (l / 2));
            obb.vertices[1] = cc.worldPosition - (obb.axes[0] * (w / 2)) + (obb.axes[1] * (h / 2)) + (obb.axes[2] * (l / 2));
            obb.vertices[2] = cc.worldPosition + (obb.axes[0] * (w / 2)) - (obb.axes[1] * (h / 2)) + (obb.axes[2] * (l / 2));
            obb.vertices[3] = cc.worldPosition - (obb.axes[0] * (w / 2)) - (obb.axes[1] * (h / 2)) + (obb.axes[2] * (l / 2));
            obb.vertices[4] = cc.worldPosition + (obb.axes[0] * (w / 2)) + (obb.axes[1] * (h / 2)) - (obb.axes[2] * (l / 2));
            obb.vertices[5] = cc.worldPosition - (obb.axes[0] * (w / 2)) + (obb.axes[1] * (h / 2)) - (obb.axes[2] * (l / 2));
            obb.vertices[6] = cc.worldPosition + (obb.axes[0] * (w / 2)) - (obb.axes[1] * (h / 2)) - (obb.axes[2] * (l / 2));
            obb.vertices[7] = cc.worldPosition - (obb.axes[0] * (w / 2)) - (obb.axes[1] * (h / 2)) - (obb.axes[2] * (l / 2));

            // Precálculo de los planos
            // Cada plano se define por su normal (eje) y un punto (uno de los vértices)
            obb.planes[0].normal = obb.axes[0]; // Plano positivo en X
            obb.planes[0].d = obb.planes[0].normal.dotProduct(obb.vertices[0]); // Distancia al origen
            obb.planes[1].normal = -obb.axes[0]; // Plano negativo en X
            obb.planes[1].d = obb.planes[1].normal.dotProduct(obb.vertices[1]);

            obb.planes[2].normal = obb.axes[1]; // Plano positivo en Y
            obb.planes[2].d = obb.planes[2].normal.dotProduct(obb.vertices[0]);
            obb.planes[3].normal = -obb.axes[1]; // Plano negativo en Y
            obb.planes[3].d = obb.planes[3].normal.dotProduct(obb.vertices[2]);

            obb.planes[4].normal = obb.axes[2]; // Plano positivo en Z
            obb.planes[4].d = obb.planes[4].normal.dotProduct(obb.vertices[0]);
            obb.planes[5].normal = -obb.axes[2]; // Plano negativo en Z
            obb.planes[5].d = obb.planes[5].normal.dotProduct(obb.vertices[4]);

            // Precálculo de proyecciones máximas y mínimas en los ejes locales
            for (int i = 0; i < 3; ++i) {
                float minProj = std::numeric_limits<float>::max();
                float maxProj = std::numeric_limits<float>::lowest();
                for (const auto& vertex : obb.vertices) {
                    float proj = vertex.dotProduct(obb.axes[i]);
                    minProj = std::min(minProj, proj);
                    maxProj = std::max(maxProj, proj);
                }
                obb.minProj[i] = minProj;
                obb.maxProj[i] = maxProj;
            }

            // Asignar el OBB al collider
            cc.obb = obb;
        }  
        auto& wall = LM.createEntity(); 
        LM.addComponent<CPhysics>(wall, CPhysics{.position=pos, .orientation=orientation});  
        LM.addComponent<CDamage>(wall, CDamage{.damage=1000});

        LM.addComponent<CCollider>(wall,cc );  
        LM.addTag<TPassiveCollider>(wall);
        LM.addTag<TDoDamage>(wall);
    }
    
    void createTakoyaki( json const& data, AIManager& AIM ){
        //----------------------------------------------------------------------
        // Leer los datos del JSON
        //----------------------------------------------------------------------   

        // Posicion incial
        vec3D<float> pos { data["x"], data["y"], data["z"] };
        float Vmax = data["vMax"];
        int maxL = data["maxLife"];
        float ori = data["orien_y"];


        // Altura, ancho, largo
        float w = data["width"];   
        float h = data["height"];   
        float l = data["length"];  
        float scale = 1.f; 

        // Cálculo del radio
        float radius = std::min(w, l) / 2.0f;
        // Calculo altura
        float cylHeight = std::max(0.0f, h - 2.0f * radius);

       // assert( (cylHeight >= 2*radius) && "Dimensiones del modelo sin sentido geometrico");

        // Vision
        float fov = data["fov"];
        float visionD = data["visionDist"];

        // AI data
        float arrivalRad = data["arrivalRad"];
        float time2A = data["time2A"];
        float percepT = data["percepT"];
        float safeDist = data["safeDist"];
        float radioDist = data["radioDist"];

        float cc = data["CC"];

        float lvl = data["level"];

        // Puntos de la patrulla
        std::vector<Point3D_t> patrolPoints;
        auto& patrolArray = data["patrol"];  // Referencia al array JSON

        // Verificar que el array tiene un número múltiplo de 3
        assert(patrolArray.is_array() && patrolArray.size() % 3 == 0);
        for ( std::size_t i = 0; i < patrolArray.size(); i+=3) {
            patrolPoints.emplace_back(patrolArray[i]
                                    , patrolArray[i+1]
                                    ,patrolArray[i+2]);
        }
        
        auto tako = LM.createEmptyEntity();
        LM.addComponent<CPhysics>(tako,CPhysics{.position=pos , .orientation=ori, .v_linear=1.f, .KMaxVLin = Vmax });

        // Get player model
        auto mod = FM.getModelPath("tako");
        auto text = FM.getTextPath("tako");
        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text);
        // Set model info
        LM.addComponent<CRender>(tako, scale, scale, scale, 0, 0, 0, 255,RenderObjectType::MODEL_3D, modI);     
        LM.addComponent<CCollider>(tako, CCollider{.type=CCollider::Type::CAPSULE,.radius=radius, .height=cylHeight, .bug_color=ROJO_t, .alpha=150 });
        LM.addComponent<CPerception>(tako, CPerception{.r=50, .fov=fov, .visionDistance=visionD, .type= visionTypes::VISION_CONE });
        LM.addComponent<CHealth>(tako, CHealth{ .health=maxL, .hMax=maxL});
        LM.addComponent<CState>(tako, CState{});
        LM.addComponent<CPathfinder>(tako, CPathfinder{.level = lvl});
        auto& cd = LM.addComponent<CCooldown>(tako, CCooldown{}); 
        cd[CooldownType::Shoot].cooldownTime = cc;
        auto& cse = LM.addComponent<CSound>(tako);
        cse.addSound("Jugador/impactoAtaques");
        cse.addSound("Enemigo/enemigoVoz");
        cse.getSoundData("Enemigo/enemigoVoz").shouldPlay = true;
        // Añadir el componenete de IA con el arbol creado
        LM.addComponent<AIComponent>(tako,AIComponent{.arrivalRadius=arrivalRad, .time2arrive=time2A, .perception_time=percepT, .BTId=AIM.createTakoBT( patrolPoints ) , .safe_distance = safeDist , .radio_distance = radioDist, .path=patrolPoints});
        LM.addTag<TEnemy>(tako);
        LM.addTag<TTakoyaki>(tako);
        LM.addTag<TGravityAffected>(tako);
        LM.addTag<TActiveCollider>(tako);
        LM.addTag<TPassiveCollider>(tako);
        LM.getStack().push(tako);
    }

    void createPushCube( json const& data ) {
        //----------------------------------------------------------------------
        // Leer los datos del JSON
        //----------------------------------------------------------------------   
        // Posicion incial
        vec3D<float> pos { data["x"], data["y"], data["z"] };

        // Altura, ancho, largo
        float w = data["width"];   
        float h = data["height"];   
        float l = data["length"]; 

        std::string mod{""};
        // Get player model
        if(data["name"] == "dungeon1/Caja"){
            mod = FM.getModelPath("Caja");
        }else{
            mod = FM.getModelPath("Caja_alta");
        }
        auto text = FM.getTextPath("box_texture");
        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text);
        
        auto cube = LM.createEmptyEntity(); 
        LM.addComponent<CPhysics>(cube, CPhysics{ .position = pos, .restitution = 0.6 });        
        LM.addComponent<CRender>(cube, 1.f, 1.f, 1.f, 120, 30, 0, 255,RenderObjectType::MODEL_3D, modI);          
        LM.addComponent<CCollider>(cube,CCollider{ .type=CCollider::Type::AABB, .size={w, h, l}, .bug_color=ROJO_t, .alpha=150 }); 
        LM.addTag<TDraggable>(cube);
        LM.addTag<TGravityAffected>(cube); 
        LM.addTag<TActiveCollider>(cube); 
        LM.addTag<TPassiveCollider>(cube); 
        LM.getStack().push(cube);

    }

    void createBullet( vec3D<float> pos, float dir, float Vmax, int dmg, float slow, int type) {

        //type: 0:player, 1:tako...

        // Pedir al LM una entidad vacia fuera del vector principal
        Entity shot = LM.createEmptyEntity();
        // añadir los componentes que necesite
        LM.addComponent<CPhysics>(shot, CPhysics{.position=pos, .orientation=dir, .KMaxVLin = Vmax});

        if(type == 0){
            auto mod = FM.getModelPath("esfera");
            auto text = FM.getTextPath("");
            // Load model and texture
            auto modI = FM.getFacade()->getModel(mod,text);
            LM.addComponent<CRender>(shot, 1.5f, 1.5f, 1.5f, 130, 130, 130, 255,RenderObjectType::MODEL_3D, modI);
            LM.addComponent<CLight>(shot, 0.2f, 0.94f, 1.f, 250);
        }else if(type == 1){
            auto mod = FM.getModelPath("minitako");
            auto text = FM.getTextPath("minitako");
            // Load model and texture
            auto modI = FM.getFacade()->getModel(mod,text);
            LM.addComponent<CRender>(shot, 1.5f, 1.5f, 1.5f, 130, 130, 130, 255,RenderObjectType::MODEL_3D, modI);
        }


        LM.addComponent<CLifeTime>(shot, CLifeTime{.lifetime=20});
        auto& s = LM.addComponent<CSound>(shot);
        s.addSound("Efectos/proyectil");
        s.getSoundData("Efectos/proyectil").shouldPlay = true;

        vec3D<float> direction = { std::cos(dir), 0.f, std::sin(dir) };
        direction = direction * 1.5f; // Desplazar en la dirección de disparo
        LM.addComponent<CCollider>(shot, CCollider{.type=CCollider::Type::SPHERE,.radius = 1.5f, .offset= direction });
        LM.addComponent<CDamage>(shot, CDamage{.damage = dmg, .debuf_t=State_t::Slow,.debuf_duration=0.75f,.slow_percent=slow});
        
        LM.addTag<TBullet>(shot);
        LM.addTag<TSlows>(shot);
        LM.addTag<TDoDamage>(shot);
        LM.addTag<TPassiveCollider>(shot);
        LM.addTag<TActiveCollider>(shot);
        LM.addTag<TDestroyOnImpact>(shot);
        // Añadir esta a la pila del LM que la añadira al EM al final del frame
        LM.getStack().push(shot);
    }


    void createSpiderweb( vec3D<float> pos, float dir, float Vmax, int dmg ) {
        // Pedir al LM una entidad vacia fuera del vector principal
        Entity shot = LM.createEmptyEntity();
        // añadir los componentes que necesite
        LM.addComponent<CPhysics>(shot, CPhysics{.position=pos, .orientation=dir, .KMaxVLin = Vmax});

        // Get player model
        auto mod = FM.getModelPath("cubo");
        auto text = FM.getTextPath("");
        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text);
        LM.addComponent<CRender>(shot, 10.f, 1.0f, 1.0f, 130, 130, 130, 255,RenderObjectType::MODEL_3D, modI);

        LM.addComponent<CLifeTime>(shot, CLifeTime{.lifetime=20});
        auto& s = LM.addComponent<CSound>(shot);
        s.addSound("Efectos/proyectil");
        s.getSoundData("Efectos/proyectil").shouldPlay = true;

        vec3D<float> direction = { std::cos(dir), 0.f, std::sin(dir) };
        direction = direction * 1.5f; // Desplazar en la dirección de disparo
        LM.addComponent<CCollider>(shot, CCollider{.type=CCollider::Type::OBB,.offset= direction });
        LM.addComponent<CDamage>(shot, CDamage{.damage = dmg, .debuf_t=State_t::Root,.debuf_duration=3.5f});
        
        LM.addTag<TBullet>(shot);
        LM.addTag<TDoDamage>(shot);
        LM.addTag<TSpyderweb>(shot);
        LM.addTag<TPassiveCollider>(shot);
        LM.addTag<TActiveCollider>(shot);
        LM.addTag<TDestroyOnImpact>(shot);
        // Añadir esta a la pila del LM que la añadira al EM al final del frame
        LM.getStack().push(shot);
    }


    void createShockAttk( vec3D<float> pos, CCollider::OBB obb, float w, float h, float l, float dir ) {
        auto e1 = LM.createEmptyEntity();
        LM.addComponent<CPhysics>(e1, CPhysics{.position = pos, .orientation = dir});

        // Get player model
        auto mod = FM.getModelPath("ataque_basico");
        auto text = FM.getTextPath("");
        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text);
        LM.addComponent<CRender>(e1, 10, 4, 10, 200, 122, 255, 255,RenderObjectType::MODEL_3D, modI);
        LM.addComponent<CLight>(e1, 0.78f, 0.47f, 1.f, 150);

        LM.addComponent<CCollider>(e1,CCollider{.type=CCollider::Type::OBB
                                            ,    .obb=obb
                                            ,    .size=vec3D{w, h, l}
                                            ,    .offset= vec3D<float>{0,0,0}, .bug_color=AZUL_t,.alpha=150} );
        LM.addComponent<CLifeTime>(e1,CLifeTime{0.5f});
        LM.addComponent<CDamage>(e1, CDamage{.damage = 20});
        LM.addTag<TMechanic>(e1);
        LM.addTag<TDoDamage>(e1);
        LM.addTag<TBatack>(e1);
        LM.addTag<TPush>(e1);
        LM.addTag<TAnimation>(e1);
        LM.addTag<TPassiveCollider>(e1);
        LM.addTag<TDestroyOnImpact>(e1);
        LM.getStack().push(e1);
    }

    void createBite( vec3D<float> pos, CCollider::OBB obb, float w, float h, float l, float dir ) {
        //TODO: VENIR AQUI DONDE SE CREA
        auto e1 = LM.createEmptyEntity();
        LM.addComponent<CPhysics>(e1, CPhysics{.position = pos, .orientation = dir});

        // Get player model
        auto mod = FM.getModelPath("cubo");
        auto text = FM.getTextPath("");
        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text);
        LM.addComponent<CRender>(e1, w, h, l, 200, 0, 0, 255,RenderObjectType::MODEL_3D, modI);

        LM.addComponent<CCollider>(e1,CCollider{.type=CCollider::Type::OBB
                                            ,    .obb=obb
                                            ,    .size=vec3D{w, h, l}
                                            ,    .offset= vec3D<float>{0,0,0}, .bug_color=ROJO_t,.alpha=150} );
        LM.addComponent<CLifeTime>(e1,CLifeTime{0.25f});
        LM.addComponent<CDamage>(e1, CDamage{.damage = 5});
        LM.addTag<TDoDamage>(e1);
        LM.addTag<TPassiveCollider>(e1);
        LM.addTag<TDestroyOnImpact>(e1);
        LM.getStack().push(e1);
    }

    void createShield(vec3D<float> pos, CCollider::OBB obb, float w, float h, float l, float dir) {
        auto e3 = LM.createEmptyEntity();
        LM.addComponent<CPhysics>(e3, CPhysics{.position = pos, .orientation = dir});

        // Get player model
        auto mod = FM.getModelPath("escudo");
        auto text = FM.getTextPath("");
        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text);
        LM.addComponent<CRender>(e3, w, h, l, 0, 228, 48, 255,RenderObjectType::MODEL_3D, modI);
        LM.addComponent<CLight>(e3, 0.f, 1.f, 0.f, 150);
        LM.addComponent<CCollider>(e3,CCollider{.type=CCollider::Type::OBB
                                            ,    .obb=obb
                                            ,    .size=vec3D{w, h, l}
                                            ,    .offset= vec3D<float>{0,0,0}, .bug_color=AZUL_t,.alpha=150} );
        LM.addComponent<CLifeTime>(e3,CLifeTime{0.5});
        LM.addTag<TShield>(e3);
        LM.addTag<TPassiveCollider>(e3);
        LM.addTag<TMechanic>(e3);
        LM.getStack().push(e3);
    }

    void createBigShock( vec3D<float> pos) {
        //TODO: aqui tambien se crea
        auto pw = LM.createEmptyEntity();
        LM.addComponent<CPhysics>(pw, CPhysics{.position = pos});

        // Get player model
        auto mod = FM.getModelPath("ataque_cargado"); 
        auto text = FM.getTextPath("");
        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text); 
        LM.addComponent<CRender>(pw, 16.0f, 2.0f, 16.0f, 0, 121, 241, 255,RenderObjectType::MODEL_3D, modI);
        LM.addComponent<CLight>(pw, 0.0f, 0.47f, 0.94f, 150);

        LM.addComponent<CLifeTime>(pw,CLifeTime{0.5});
        LM.addComponent<CCollider>(pw,CCollider{.type=CCollider::Type::AABB, .size={20.f,2.f,20.f}});
        LM.addComponent<CDamage>(pw, CDamage{.damage = 0, .debuf_t=State_t::Knock_Up, .debuf_duration=1});
        LM.addTag<TMechanic>(pw);
        LM.addTag<TDoDamage>(pw);
        LM.addTag<TAnimation>(pw);
        LM.addTag<TPassiveCollider>(pw);
        LM.addTag<TKnockUp>(pw);
        LM.addTag<TPowerAtt>(pw);
        LM.getStack().push(pw);
    }

    void createPlayer( json const& pData) {
        //----------------------------------------------------------------------
        // Leer los datos iniciales del JSON
        //----------------------------------------------------------------------
        // Posicion inical del jugador
        vec3D<float> initPos { pData["x"],pData["y"],pData["z"] };
        // Dimensiones del Colider
        float w = pData["width"];
        float h = pData["height"];
        float l = pData["length"];
        float scale = 7.5;
        w*=scale;
        h*=scale;
        l*=scale;

        // Cálculo del radio
        float radius = std::min(w, l) / 2.0f;
        // Calculo altura
        float cylHeight = std::max(0.0f, h - 2.0f * radius);

        //assert( (cylHeight >= 2*radius) && "Dimensiones del modelo sin sentido geometrico");

        // maxMana
        float maxM = pData["maxMana"];
        int maxL = pData["maxLife"];

        // Cooldowns
        std::vector<float> cooldowns = pData["cooldowns"].get<std::vector<float>>();

        Entity& player = LM.createEntity();
        auto& p = LM.addComponent<CPhysics>(player, CPhysics{.position = initPos,.KMaxVLin=28}); 

        // Get player model
        //auto mod = "./assets/objects/models/player.dae";
        auto mod = FM.getModelPath("player_idle");
        auto text = FM.getTextPath("player");
        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text);
        // Set model info
        LM.addComponent<CRender>(player, scale, scale, scale, 0, 121, 241, 255,RenderObjectType::MODEL_3D,modI); 


        LM.addComponent<CInventory>(player, CInventory{.hasGun = false, .numKeys = 0});
        LM.addComponent<CState>(player, CState{});
        LM.addComponent<CCollider>(player, CCollider {.type = CCollider::Type::CAPSULE, .radius=radius,.height=cylHeight, .offset={0,-0.3f,0}, .bug_color= AZUL_t, .alpha=100});  
        auto& mana = LM.addComponent<CMana>(player, CMana{.maxMana=maxM,.currentMana=maxM,.regenFactor=0});
        auto& cold = LM.addComponent<CCooldown>(player, CCooldown{});
        cold[CooldownType::Bscattack].cooldownTime =  cooldowns[0];
        cold[CooldownType::Shoot].cooldownTime =  cooldowns[1];
        cold[CooldownType::Shield].cooldownTime =  cooldowns[2];
        cold[CooldownType::Dash].cooldownTime =  cooldowns[3];
        auto& cs = LM.addComponent<CSound>(player);
        cs.addSound("Jugador/escudo");
        cs.addSound("Jugador/pasos");
        cs.addSound("Jugador/ataqueCargado");
        cs.addSound("Jugador/salto");
        cs.addSound("Jugador/impactoAtaques");
        cs.addSound("Jugador/ataquesDistancia");
        cs.addSound("Jugador/recibirGolpe");
        cs.addSound("Jugador/recibirMagia");
        cs.addSound("Jugador/dash");
        cs.addSound("Jugador/ataqueBasico");

        cs.addSound("Efectos/vida");
        cs.addSound("Efectos/mana");
        cs.addSound("Efectos/moneda");
     
        auto& hc = LM.addComponent<CHealth>(player, CHealth{.health=maxL, .hMax=maxL});     
        LM.addTag<TPlayer>(player);
        LM.addTag<TGravityAffected>(player);
        LM.addTag<TActiveCollider>(player);
        LM.addTag<TPassiveCollider>(player);
        LM.addComponent<CDialogue>(player);
        LM.addComponent<CSwitch>(player, CSwitch{});

        // Evento para la muerte del jugador
        LM.suscribirse<PlayerDeath>([&p,&hc,&mana,initPos](const PlayerDeath&) {
            // Reiniciamos la vida, mana y poscion del jugador
            hc.health = hc.hMax;
            mana.currentMana = mana.maxMana;
            mana.regenFactor = 0;
            p.position = initPos;
        });
    }
    
    // Función para obtener el modelo y la textura aleatoriamente
    void getRandomModelAndTexture(std::string& model, std::string& texture) {
        // Inicializar la semilla para la generación de números aleatorios
        std::srand(std::time(nullptr));

        // Generar un número aleatorio entre 0 y 1
        int randomIndex = std::rand() % 2;

        // Asignar el string correspondiente basado en el número aleatorio
        if (randomIndex == 0) {
            model = "Wanyuudou_1";
            texture = "Wanyuudou_1";
        } else {
            model = "Wanyuudou_2";
            texture = "Wanyuudou_2";
        }
    }

    void createBounceEnemy( json const& data) {
        //----------------------------------------------------------------------
        // Leer los datos del JSON
        //----------------------------------------------------------------------   
        // Posicion incial
        vec3D<float> pos { data["x"], data["y"], data["z"] };
        float ori = data["orien_y"];
        float Vmax = data["vMax"];
        int maxL = data["maxLife"];

        // Altura, ancho, largo
        float w = data["width"];   
        float h = data["height"];   
        float l = data["length"]; 
        float scale = 1.f;

        // Daño y CC
        int dmg = data["damage"]; 
        float cc = data["CC"]; 

        Entity bounce = LM.createEmptyEntity();
        LM.addComponent<CPhysics>(bounce,CPhysics{.position = pos, .velocitys = {-25, 0, -25}, .orientation = ori, .v_linear =Vmax, .KMaxVLin=Vmax, .restitution = 1.f, .kDrag = 0.f });
        
        // Get player model

        std::string model;
        std::string texture;

        // Obtener el modelo y la textura aleatoriamente
        getRandomModelAndTexture(model, texture);

        auto mod = FM.getModelPath(model);
        auto text = FM.getTextPath(texture);
        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text);
        // Set model info 
        
        LM.addComponent<CRender>(bounce, scale, scale, scale, 135, 206, 235, 255,RenderObjectType::MODEL_3D,modI);
        LM.addComponent<CState>(bounce, CState{});
        LM.addComponent<CCollider>(bounce, CCollider{.type=CCollider::Type::AABB,.size=vec3D{w,h,l}, .bug_color=ROJO_t, .alpha=150});
        LM.addComponent<CHealth>(bounce, maxL, maxL);      
        LM.addComponent<CDamage>(bounce, CDamage{.damage = dmg, .debuf_t=State_t::Knock_Up, .debuf_duration=0.5});
        auto& cd2 = LM.addComponent<CCooldown>(bounce, CCooldown{});
        cd2[CooldownType::Bscattack].cooldownTime =  cc;
        auto& csb = LM.addComponent<CSound>(bounce);
        csb.addSound("Jugador/impactoAtaques");
        csb.addSound("Enemigo/bouncers");
        csb.getSoundData("Enemigo/bouncers").shouldPlay = true;
        LM.addTag<TEnemy>(bounce);    
        LM.addTag<TBounce>(bounce);    
        LM.addTag<TDoDamage>(bounce);    
        LM.addTag<TGenericEnemy>(bounce);
        LM.addTag<TDraggable>(bounce); 
        LM.addTag<TActiveCollider>(bounce); 
        LM.addTag<TPassiveCollider>(bounce); 
        LM.getStack().push(bounce);
    }

    void creatFloor( json const& data, vec3D<int> ) {
        //----------------------------------------------------------------------
        // Leer los datos del JSON
        //----------------------------------------------------------------------   
        // Posicion incial
        vec3D<float> pos { data["x"], data["y"], data["z"] };

        // Altura, ancho, largo
        float w = data["width"];   
        float h = data["height"];   
        float l = data["length"]; 

        // Rotacion en Y
        float orientation = data["orien_y"];

        CCollider cc {.type=CCollider::Type::AABB, .worldPosition=pos, .size={w, h, l}, .offset{0,0,0}, .bug_color=AMARILLO_t, .alpha=120};
        if (orientation != 0) {
            orientation *= -1;
            cc.type = CCollider::Type::OBB;
            CCollider::OBB obb{};
            obb.Yrotation = orientation;
            // Calcular los ejes rotados
            obb.axes[0] = {std::cos(orientation), 0, std::sin(orientation)}; // Eje X rotado
            obb.axes[1] = {0, 1, 0};                                     // Eje Y fijo (no rota)
            obb.axes[2] = {-std::sin(orientation), 0, std::cos(orientation)}; // Eje Z rotado
            
            // Normalizar los ejes
            obb.axes[0] = obb.axes[0].normalized();
            obb.axes[1] = obb.axes[1].normalized();
            obb.axes[2] = obb.axes[2].normalized();

            // Precálculo de los vértices
            obb.vertices[0] = cc.worldPosition + (obb.axes[0] * (w / 2)) + (obb.axes[1] * (h / 2)) + (obb.axes[2] * (l / 2));
            obb.vertices[1] = cc.worldPosition - (obb.axes[0] * (w / 2)) + (obb.axes[1] * (h / 2)) + (obb.axes[2] * (l / 2));
            obb.vertices[2] = cc.worldPosition + (obb.axes[0] * (w / 2)) - (obb.axes[1] * (h / 2)) + (obb.axes[2] * (l / 2));
            obb.vertices[3] = cc.worldPosition - (obb.axes[0] * (w / 2)) - (obb.axes[1] * (h / 2)) + (obb.axes[2] * (l / 2));
            obb.vertices[4] = cc.worldPosition + (obb.axes[0] * (w / 2)) + (obb.axes[1] * (h / 2)) - (obb.axes[2] * (l / 2));
            obb.vertices[5] = cc.worldPosition - (obb.axes[0] * (w / 2)) + (obb.axes[1] * (h / 2)) - (obb.axes[2] * (l / 2));
            obb.vertices[6] = cc.worldPosition + (obb.axes[0] * (w / 2)) - (obb.axes[1] * (h / 2)) - (obb.axes[2] * (l / 2));
            obb.vertices[7] = cc.worldPosition - (obb.axes[0] * (w / 2)) - (obb.axes[1] * (h / 2)) - (obb.axes[2] * (l / 2));

            // Precálculo de los planos
            // Cada plano se define por su normal (eje) y un punto (uno de los vértices)
            obb.planes[0].normal = obb.axes[0]; // Plano positivo en X
            obb.planes[0].d = obb.planes[0].normal.dotProduct(obb.vertices[0]); // Distancia al origen
            obb.planes[1].normal = -obb.axes[0]; // Plano negativo en X
            obb.planes[1].d = obb.planes[1].normal.dotProduct(obb.vertices[1]);

            obb.planes[2].normal = obb.axes[1]; // Plano positivo en Y
            obb.planes[2].d = obb.planes[2].normal.dotProduct(obb.vertices[0]);
            obb.planes[3].normal = -obb.axes[1]; // Plano negativo en Y
            obb.planes[3].d = obb.planes[3].normal.dotProduct(obb.vertices[2]);

            obb.planes[4].normal = obb.axes[2]; // Plano positivo en Z
            obb.planes[4].d = obb.planes[4].normal.dotProduct(obb.vertices[0]);
            obb.planes[5].normal = -obb.axes[2]; // Plano negativo en Z
            obb.planes[5].d = obb.planes[5].normal.dotProduct(obb.vertices[4]);

            // Precálculo de proyecciones máximas y mínimas en los ejes locales
            for (int i = 0; i < 3; ++i) {
                float minProj = std::numeric_limits<float>::max();
                float maxProj = std::numeric_limits<float>::lowest();
                for (const auto& vertex : obb.vertices) {
                    float proj = vertex.dotProduct(obb.axes[i]);
                    minProj = std::min(minProj, proj);
                    maxProj = std::max(maxProj, proj);
                }
                obb.minProj[i] = minProj;
                obb.maxProj[i] = maxProj;
            }

            // Asignar el OBB al collider
            cc.obb = obb;
        }

        
        auto& floor = LM.createEntity(); 
        LM.addComponent<CPhysics>(floor, CPhysics{.position=pos,.orientation= orientation}); 
        
        // // Get player model
        // auto mod = FM.getModelPath("cubo");
        // auto text = FM.getTextPath("cubo");
        // // Load model and texture
        // auto modI = FM.getFacade()->getModel(mod,text);
        // // Set model info       
        // LM.addComponent<CRender>(floor, w, h, l, 255, 255, 255, 255,RenderObjectType::MODEL_3D, modI);          
        
        
        LM.addComponent<CCollider>(floor, cc );  
        LM.addTag<TFloor>(floor);
        LM.addTag<TPassiveCollider>(floor);

        
        
    }

    void createWall( json const& data, vec3D<int> , bool door = false) {
        //----------------------------------------------------------------------
        // Leer los datos del JSON
        //----------------------------------------------------------------------   
        // Posicion incial
        vec3D<float> pos { data["x"], data["y"], data["z"] };

        // Altura, ancho, largo
        float w = data["width"];   
        float h = data["height"];   
        float l = data["length"]; 

        // Rotacion en Y
        float orientation = data["orien_y"];

        CCollider cc {.type=CCollider::Type::AABB, .worldPosition=pos, .size={w, h, l}, .offset{0,0,0}, .bug_color=AMARILLO_t, .alpha=120};
        if (orientation != 0) {
            orientation *=-1;

            cc.type = CCollider::Type::OBB;
            CCollider::OBB obb{};
            obb.Yrotation = orientation;
            // Calcular los ejes rotados
            obb.axes[0] = {std::cos(orientation), 0, std::sin(orientation)}; // Eje X rotado
            obb.axes[1] = {0, 1, 0};                                     // Eje Y fijo (no rota)
            obb.axes[2] = {-std::sin(orientation), 0, std::cos(orientation)}; // Eje Z rotado
            
            // Normalizar los ejes
            obb.axes[0] = obb.axes[0].normalized();
            obb.axes[1] = obb.axes[1].normalized();
            obb.axes[2] = obb.axes[2].normalized();

            // Precálculo de los vértices
            obb.vertices[0] = cc.worldPosition + (obb.axes[0] * (w / 2)) + (obb.axes[1] * (h / 2)) + (obb.axes[2] * (l / 2));
            obb.vertices[1] = cc.worldPosition - (obb.axes[0] * (w / 2)) + (obb.axes[1] * (h / 2)) + (obb.axes[2] * (l / 2));
            obb.vertices[2] = cc.worldPosition + (obb.axes[0] * (w / 2)) - (obb.axes[1] * (h / 2)) + (obb.axes[2] * (l / 2));
            obb.vertices[3] = cc.worldPosition - (obb.axes[0] * (w / 2)) - (obb.axes[1] * (h / 2)) + (obb.axes[2] * (l / 2));
            obb.vertices[4] = cc.worldPosition + (obb.axes[0] * (w / 2)) + (obb.axes[1] * (h / 2)) - (obb.axes[2] * (l / 2));
            obb.vertices[5] = cc.worldPosition - (obb.axes[0] * (w / 2)) + (obb.axes[1] * (h / 2)) - (obb.axes[2] * (l / 2));
            obb.vertices[6] = cc.worldPosition + (obb.axes[0] * (w / 2)) - (obb.axes[1] * (h / 2)) - (obb.axes[2] * (l / 2));
            obb.vertices[7] = cc.worldPosition - (obb.axes[0] * (w / 2)) - (obb.axes[1] * (h / 2)) - (obb.axes[2] * (l / 2));

            // Precálculo de los planos
            // Cada plano se define por su normal (eje) y un punto (uno de los vértices)
            obb.planes[0].normal = obb.axes[0]; // Plano positivo en X
            obb.planes[0].d = obb.planes[0].normal.dotProduct(obb.vertices[0]); // Distancia al origen
            obb.planes[1].normal = -obb.axes[0]; // Plano negativo en X
            obb.planes[1].d = obb.planes[1].normal.dotProduct(obb.vertices[1]);

            obb.planes[2].normal = obb.axes[1]; // Plano positivo en Y
            obb.planes[2].d = obb.planes[2].normal.dotProduct(obb.vertices[0]);
            obb.planes[3].normal = -obb.axes[1]; // Plano negativo en Y
            obb.planes[3].d = obb.planes[3].normal.dotProduct(obb.vertices[2]);

            obb.planes[4].normal = obb.axes[2]; // Plano positivo en Z
            obb.planes[4].d = obb.planes[4].normal.dotProduct(obb.vertices[0]);
            obb.planes[5].normal = -obb.axes[2]; // Plano negativo en Z
            obb.planes[5].d = obb.planes[5].normal.dotProduct(obb.vertices[4]);

            // Precálculo de proyecciones máximas y mínimas en los ejes locales
            for (int i = 0; i < 3; ++i) {
                float minProj = std::numeric_limits<float>::max();
                float maxProj = std::numeric_limits<float>::lowest();
                for (const auto& vertex : obb.vertices) {
                    float proj = vertex.dotProduct(obb.axes[i]);
                    minProj = std::min(minProj, proj);
                    maxProj = std::max(maxProj, proj);
                }
                obb.minProj[i] = minProj;
                obb.maxProj[i] = maxProj;
            }

            // Asignar el OBB al collider
            cc.obb = obb;
        }  
        auto& wall = LM.createEntity(); 
        LM.addComponent<CPhysics>(wall, CPhysics{.position=pos, .orientation=orientation});  

        
        // // Get player model
        // auto mod = FM.getModelPath("cubo");
        // auto text = FM.getTextPath("cubo");
        // // Load model and texture
        // auto modI = FM.getFacade()->getModel(mod,text);
        // // Set model info      
        // LM.addComponent<CRender>(wall, w, h, l, 255, 255, 255, 255,RenderObjectType::MODEL_3D, modI);      
        
        

        LM.addComponent<CCollider>(wall,cc );  
        LM.addTag<TWall>(wall);
        LM.addTag<TPassiveCollider>(wall);
        if ( door ) {
            LM.addTag<TDestroyable>(wall);
            LM.addTag<TActiveCollider>(wall);
        }
        
    }

    void createDoor( json const& data, vec3D<int> color) {

        //----------------------------------------------------------------------
        // Leer los datos del JSON
        //----------------------------------------------------------------------   

        // Posicion incial
        vec3D<float> pos { data["x"], data["y"], data["z"] };

        // Altura, ancho, largo
        float w = data["width"];
        float h = data["height"];
        float l = data["length"];

        //DEBUG_LOG("ES DE: " << w << ", " << h << ", " << l); 

        //float orientation = data["orien_y"];

        // Posicion final
        vec3D<float> posF { data["x_end"], data["y_end"], data["z_end"]} ;

        auto& door = LM.createEntity();
        LM.addComponent<CPhysics>(door, CPhysics{.position=pos});

        // Get player model
        std::string p = data["name"];
        auto mod = FM.getModelPath(p);
        auto text = FM.getTextPath("dungeon_door_texture");
        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text);
        // Set model info   
        LM.addComponent<CRender>(door, 1.f, 1.f, 1.f, color.x(), color.y(), color.z(), 255,RenderObjectType::MODEL_3D, modI); ;

        CCollider cc {.type=CCollider::Type::AABB, .worldPosition=pos, .size={w, h, l}, .offset{0,0,0}, .bug_color=AMARILLO_t, .alpha=120};

        LM.addComponent<CCollider>(door,cc );
        LM.addComponent<CDoor>(door, CDoor{.posIni = pos, .posFin = posF});
        auto& csdoor = LM.addComponent<CSound>(door);
        csdoor.addSound("Efectos/cerradura");
        csdoor.addSound("Efectos/moverPuerta");
        csdoor.addSound("Efectos/tictac");
        LM.addTag<TDoor>(door);
        LM.addTag<TPassiveCollider>(door);
        LM.addTag<TWall>(door);

        lastDoor = door.getID();
    }

    void crateLockedDoor(json const& data, vec3D<int> color) {
        //----------------------------------------------------------------------
        // Leer los datos del JSON
        //----------------------------------------------------------------------   

        // Posicion incial
        vec3D<float> pos { data["x"], data["y"], data["z"] };

        // Altura, ancho, largo
        float w = data["width"];
        float h = data["height"];
        float l = data["length"];
        // Rotacion en Y
        //float orientation = data["orien_y"];

        CCollider cc {.type=CCollider::Type::AABB, .worldPosition=pos, .size={w, h, l}, .offset{0,0,0}, .bug_color=AMARILLO_t, .alpha=120};

        // Posicion final
        vec3D<float> posF { data["x_end"], data["y_end"], data["z_end"]} ;

        auto& door = LM.createEntity();
        LM.addComponent<CPhysics>(door, CPhysics{.position=pos});

        // Get player model
        std::string p = data["name"];
        auto mod = FM.getModelPath(p);
        auto text = FM.getTextPath("dungeon_door_texture");
        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text);
        // Set model info   
        LM.addComponent<CRender>(door, -1.f, 1.f, 1.f, color.x(), color.y(), color.z(), 255,RenderObjectType::MODEL_3D, modI); ;

        LM.addComponent<CCollider>(door,cc );
        LM.addComponent<CDoor>(door, CDoor{.posIni = pos, .posFin = posF, .locked = true});
        LM.addComponent<CPerception>(door, CPerception{.r=10, .type=VISION_RADIUS, .seen= false});
        LM.addComponent<AIComponent>(door);
        auto& csdoor = LM.addComponent<CSound>(door);
        csdoor.addSound("Efectos/cerradura");
        csdoor.addSound("Efectos/moverPuerta");
        csdoor.addSound("Efectos/tictac");
        LM.addTag<TDoor>(door);
        LM.addTag<TWall>(door);
        LM.addTag<TPassiveCollider>(door);
    }

    void createChest(json const& data){
        //----------------------------------------------------------------------
        // Leer los datos del JSON
        //----------------------------------------------------------------------
        // Posicion incial
        vec3D<float> pos { data["x"], data["y"], data["z"] };

        // Altura, ancho, largo
        float w = data["width"];   
        float h = data["height"];   
        float l = data["length"]; 

        //Conetnido del cofre
        int content = data["content"];

        auto& ch = LM.createEntity(); 
        LM.addComponent<CPhysics>(ch, pos);     
        // Get player model
        auto mod = FM.getModelPath("chest");
        auto text = FM.getTextPath("chest");
        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text);

        LM.addComponent<CRender>(ch, 1.f, 1.f, 1.f, TURQUESA.x(), TURQUESA.y(), TURQUESA.z(), 255,RenderObjectType::MODEL_3D, modI);
        if(content == 0){
            LM.addComponent<CInventory>(ch, CInventory{.numKeys = 1});
        }else if(content == 1){
            //para la llave del jefe
        }else if(content == 2){
            LM.addComponent<CInventory>(ch, CInventory{.hasGun = true});
        }
        LM.addComponent<CPerception>(ch, CPerception{.r=10, .type=VISION_RADIUS, .seen= false});
        LM.addComponent<AIComponent>(ch);
        LM.addComponent<CCollider>(ch,CCollider{.type=CCollider::Type::AABB, .size={w, h, l}} );  
        auto& csch = LM.addComponent<CSound>(ch);
        csch.addSound("Efectos/cerradura");
        csch.addSound("Efectos/moverPuerta");
        csch.addSound("Efectos/tictac");
        LM.addTag<TPassiveCollider>(ch);
    }
 
    void createInterruptorGolpear( json const& data, vec3D<int> colorI, vec3D<int> colorF, int id) {
        //----------------------------------------------------------------------
        // Leer los datos del JSON
        //----------------------------------------------------------------------
        // Posicion incial
        vec3D<float> pos { data["x"], data["y"], data["z"] };

        // Altura, ancho, largo
        float w = data["width"];   
        float h = data["height"];   
        float l = data["length"]; 

        auto& sw = LM.createEntity(); 
        LM.addComponent<CPhysics>(sw, pos);     
        // Get player model
        auto mod = FM.getModelPath("interruptor"); 
        auto text = FM.getTextPath("interruptor");
        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text);

        LM.addComponent<CRender>(sw, w, h, l, colorF.x(), colorF.y(), colorF.z(), 255,RenderObjectType::MODEL_3D, modI);

        LM.addComponent<CCollider>(sw,CCollider{.type=CCollider::Type::AABB, .size={w, h, l}} );
        LM.addComponent<CSwitch>(sw, CSwitch{.activeTime=data["time"], .doorId=id, .colOn=colorI, .colOff=colorF});
        auto& csw = LM.addComponent<CSound>(sw);
        csw.addSound("Efectos/cerradura");
        csw.addSound("Efectos/moverPuerta");
        csw.addSound("Efectos/tictac");
        LM.addTag<TActiveCollider>(sw);
        LM.addTag<TPassiveCollider>(sw);
        LM.addTag<TSwitchH>(sw);
    }

    void createInterruptor( json const& data, vec3D<int> colorI, vec3D<int> colorF, int id ) {
        //----------------------------------------------------------------------
        // Leer los datos del JSON
        //----------------------------------------------------------------------
        // Posicion incial
        vec3D<float> pos { data["x"], data["y"], data["z"] };

        // Altura, ancho, largo
        float w = data["width"];   
        float h = data["height"];   
        float l = data["length"]; 

        auto& sw = LM.createEntity(); 
        LM.addComponent<CPhysics>(sw, pos);        
        // Get player model
        auto mod = FM.getModelPath("interruptor");
        auto text = FM.getTextPath("interruptor"); 
        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text);
        
        LM.addComponent<CRender>(sw, w, h, l, colorF.x(), colorF.y(), colorF.z(), 255,RenderObjectType::MODEL_3D, modI);
        LM.addComponent<CCollider>(sw,CCollider{.type=CCollider::Type::AABB, .size={w, h, l}} );  
        LM.addComponent<CPerception>(sw, CPerception{ .r=7.5f, .type=visionTypes::VISION_RADIUS, .seen= false } );
        LM.addComponent<CSwitch>(sw, CSwitch{.activeTime=data["time"], .doorId=id, .colOn=colorI, .colOff=colorF});
        LM.addComponent<AIComponent>(sw);
        auto& csw = LM.addComponent<CSound>(sw);
        csw.addSound("Efectos/cerradura");
        csw.addSound("Efectos/moverPuerta");
        csw.addSound("Efectos/tictac");
        LM.addTag<TActiveCollider>(sw);
        LM.addTag<TPassiveCollider>(sw);
        LM.addTag<TSwitchInt>(sw);
    }

    void createPlacaPresion(json const& data, vec3D<int> colorI, vec3D<int> colorF, int id){
        //----------------------------------------------------------------------
        // Leer los datos del JSON
        //----------------------------------------------------------------------
        // Posicion incial
        vec3D<float> pos { data["x"], data["y"], data["z"] };

        // Altura, ancho, largo
        float w = data["width"];   
        float h = data["height"];   
        float l = data["length"]; 

        vec3D<float> posF { data["x"], pos.y()-h, data["z"]} ;

        auto& pp = LM.createEntity(); 
        LM.addComponent<CPhysics>(pp, pos);        
        // Get player model
        auto mod = FM.getModelPath("cubo");
        auto text = FM.getTextPath("");
        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text);
        
        LM.addComponent<CRender>(pp, w, h, l, colorF.x(), colorF.y(), colorF.z(), 255,RenderObjectType::MODEL_3D, modI);
        LM.addComponent<CCollider>(pp,CCollider{.type=CCollider::Type::AABB, .size={w, h, l}} );  
        LM.addComponent<CSwitch>(pp, CSwitch{.activeTime=data["time"], .doorId=id, .colOn=colorI, .colOff=colorF});
        LM.addComponent<CDoor>(pp, CDoor{.posIni=pos, .posFin=posF});
        auto& cspp = LM.addComponent<CSound>(pp);
        cspp.addSound("Efectos/cerradura");
        cspp.addSound("Efectos/moverPuerta");
        cspp.addSound("Efectos/tictac");
        LM.addTag<TActiveCollider>(pp);
        LM.addTag<TPassiveCollider>(pp);
    }

    void createDestruible(json const& data, vec3D<int> color){
        //----------------------------------------------------------------------
        // Leer los datos del JSON
        //----------------------------------------------------------------------
        // Posicion incial
        vec3D<float> pos { data["x"], data["y"], data["z"] };

        // Altura, ancho, largo
        float w = data["width"];   
        float h = data["height"];   
        float l = data["length"]; 

        auto& ob = LM.createEntity();
        LM.addComponent<CPhysics>(ob, pos);
        // Get player model
        auto mod = FM.getModelPath("jarron"); 
        auto text = FM.getTextPath("jarron");
        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text);
        LM.addComponent<CRender>(ob, w, h, l, color.x(), color.y(), color.z(), 255, RenderObjectType::MODEL_3D, modI);
        LM.addComponent<CCollider>(ob, CCollider{.type=CCollider::Type::AABB, .size{w, h, l}});
        LM.addComponent<CPowerUp>(ob);
        LM.addTag<TActiveCollider>(ob);
        LM.addTag<TPassiveCollider>(ob);
        LM.addTag<TDestroyable>(ob);
        LM.addTag<TGravityAffected>(ob);
        LM.addTag<TBox>(ob);
    }

    void createHealthPack(vec3D<float> pos){
        auto& e = LM.createEntity();

        LM.addComponent<CPhysics>(e, CPhysics{.position = pos});
        // Get model
        auto mod = FM.getModelPath("corazon");
        auto text = FM.getTextPath("corazon");
        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text);
        LM.addComponent<CRender>(e, 2.f, 2.f, 2.f, 255, 0, 0, 255, RenderObjectType::MODEL_3D, modI);

        LM.addComponent<CCollider>(e, CCollider{.type = CCollider::Type::AABB, .size={3.f, 3.f, 3.f}});
        LM.addComponent<CPowerUp>(e, CPowerUp{.healthValue = 10});
        LM.addTag<TActiveCollider>(e);
        LM.addTag<TPassiveCollider>(e);
        LM.addTag<THealthPack>(e);
        LM.addTag<TGravityAffected>(e);
    }

    void createManaPack(vec3D<float> pos){
        auto& e = LM.createEntity();

        LM.addComponent<CPhysics>(e, CPhysics{.position = pos});
        // Get model
        auto mod = FM.getModelPath("pocion");
        auto text = FM.getTextPath("pocion");
        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text);
        LM.addComponent<CRender>(e, 1.f, 1.f, 1.f, TURQUESA.x(), TURQUESA.y(), TURQUESA.z(), 255, RenderObjectType::MODEL_3D, modI);

        LM.addComponent<CCollider>(e, CCollider{.type = CCollider::Type::AABB, .size={3.f, 3.f, 3.f}});
        LM.addComponent<CPowerUp>(e, CPowerUp{.manaValue = 10});
        LM.addTag<TActiveCollider>(e);
        LM.addTag<TPassiveCollider>(e);
        LM.addTag<TManaPack>(e);
        LM.addTag<TGravityAffected>(e);
    }

    void createCoin(vec3D<float> pos){
        auto& e = LM.createEntity();

        LM.addComponent<CPhysics>(e, CPhysics{.position = pos, .orientation=std::numbers::pi});
        // Get model
        auto mod = FM.getModelPath("");
        auto text = FM.getTextPath("");
        // Load model and texture
        
        srand(time(0)); // Inicializa la semilla de numeros random
        
        int opciones[3] = {1, 5, 10};
        int indice = rand() % 3;
        int valor = opciones[indice];
        float tam = 0.f;
        if(valor == 1){ 
            tam = 2.f;
            mod = FM.getModelPath("moneda1");
            text = FM.getTextPath("moneda1_text");
        }
        else if(valor == 5){ 
            tam = 4.f; 
            mod = FM.getModelPath("moneda5");
            text = FM.getTextPath("moneda5_text");
        }
        else if(valor == 10){ 
            tam = 6.f; 
            mod = FM.getModelPath("moneda10");
            text = FM.getTextPath("moneda10_text");
        }
        auto modI = FM.getFacade()->getModel(mod,text);
        
        LM.addComponent<CRender>(e, 15, 15, 15, TARONJA.x(), TARONJA.y(), TARONJA.z(), 255, RenderObjectType::MODEL_3D, modI);

        LM.addComponent<CCollider>(e, CCollider{.type = CCollider::Type::AABB, .size={tam, tam, tam}});
        LM.addComponent<CPowerUp>(e, CPowerUp{.coinValue = valor});
        LM.addTag<TActiveCollider>(e);
        LM.addTag<TPassiveCollider>(e);
        LM.addTag<TCoin>(e);
        LM.addTag<TGravityAffected>(e);
    }

    void createSign( json const& data, vec3D<int> color ){
        //----------------------------------------------------------------------
        // Leer los datos del JSON
        //----------------------------------------------------------------------
        // Posicion incial
        DEBUG_LOG("Entro en crear cartel....")
        vec3D<float> pos { data["x"], data["y"], data["z"] };

        // Altura, ancho, largo
        float w = data["width"];   
        float h = data["height"];   
        float l = data["length"]; 

        std::string n = data["name"];
        std::string path = "assets/npcs/" + n + ".json";

        auto& s = LM.createEntity(); 
        LM.addComponent<CPhysics>(s, pos);        
        // Get player model
        auto mod = FM.getModelPath("Cartel"); 
        auto text = FM.getTextPath("Sign_texture");
        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text);
        
        LM.addComponent<CRender>(s, 1, 1, 1, color.x(), color.y(), color.z(), 255,RenderObjectType::MODEL_3D, modI);
        LM.addComponent<CCollider>(s,CCollider{.type=CCollider::Type::AABB, .size={w, h, l}} );  
        LM.addComponent<CPerception>(s, CPerception{ .r=7.5f, .type=visionTypes::VISION_RADIUS, .seen= false } );
        LM.addComponent<CDialogue>(s, CDialogue{.charName = n, .path = path});
        LM.addComponent<AIComponent>(s);
        LM.addTag<TActiveCollider>(s);
        LM.addTag<TPassiveCollider>(s);
        LM.addTag<TSign>(s);
    }

    void createCam(){
        // Iniciar los parametros de la camara
        auto& cam = LM.getSinglentonCMP<CCam>();
        cam.height = 45.f;
        cam.zoom = 30.f;
        cam.up = {0, 1, 0};
        
    }

    void createNPCs ( json const& data ){
        if( data.is_null() ) return;

        std::vector<json> npcs = data.get<std::vector<json>>();

        for(auto& npc : npcs){
            createNPC(npc);
        }
    }

    void createNPC( json const& data ) {
        //----------------------------------------------------------------------
        // Leer los datos del JSON
        //----------------------------------------------------------------------
        // Posicion incial
        vec3D<float> pos { data["x"], data["y"], data["z"] };

        // Altura, ancho, largo
        float w = data["width"];   
        float h = data["height"];   
        float l = data["length"];

        std::string n = data["name"];
        std::string path = "assets/npcs/" + n + ".json";
        

        Entity& a = LM.createEntity();


        auto mod = FM.getModelPath("");
        auto text = FM.getTextPath("");
        // Get model
        int tipo = data["type"];
        switch (tipo)
        {
        case 1:
            mod = FM.getModelPath("town/Haruto");
            text = FM.getTextPath("Male_Texture");
            break;
        case 2:
            mod = FM.getModelPath("town/Kaito1");
            text = FM.getTextPath("Male_hat_textures");
            break; 
        case 3:
            mod = FM.getModelPath("town/Sakura");
            text = FM.getTextPath("Female_long_hair_texture");
            break;
        case 4:
            mod = FM.getModelPath("town/Hana");
            text = FM.getTextPath("Female_short_hair_texture"); 
            break;
        
        default:
            mod = FM.getModelPath("town/Hana");
            text = FM.getTextPath("Female_short_hair_texture");     
            break;
        }

        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text);

        float scale = 7.5;
        LM.addComponent<CPhysics>(a, CPhysics{.position = pos, .orientation = std::numbers::pi}); 
        LM.addComponent<CRender>(a, 1, 1, 1, 0, 121, 241, 255, RenderObjectType::MODEL_3D, modI); 
        LM.addComponent<CCollider>(a, CCollider {.type = CCollider::Type::AABB, .size= vec3D<float>{w, h, l}});       
        LM.addComponent<CPerception>(a, CPerception{ .r=20, .type=visionTypes::VISION_RADIUS, .seen= false } );
        LM.addComponent<CDialogue>(a, CDialogue{.charName=n, .path=path});
        LM.addComponent<AIComponent>(a);
        LM.addTag<TNPC>(a);
        LM.addTag<TPassiveCollider>(a);
        LM.addTag<TActiveCollider>(a);
        //LM.addTag<TGravityAffected>(a);
    }

    float getRandomAngle() {

        constexpr float NE = std::numbers::pi / -4;   // Noreste (-45°)
        constexpr float SE = std::numbers::pi / 4;    // Sureste (45°)
        constexpr float NW = 3 * std::numbers::pi / 4; // Noroeste (135°)
        constexpr float SW = -3 * std::numbers::pi / 4; // Suroeste (-135°)

        constexpr float orientations[] = { NE, SE, NW, SW };

        std::random_device rd; 
        std::mt19937 gen(rd()); 
        std::uniform_int_distribution<int> distrib(0, 3); 
        
        return orientations[distrib(gen)];
    }

    void createLights(json const& data){
        if( data.is_null() ) return;

        std::vector<json> lights = data.get<std::vector<json>>();

        for(auto& light : lights){
            createLight(light);
        }
    }

    void createLight(json const& infoL){
        Entity& l = LM.createEntity();

        auto mod = FM.getModelPath("fire");
        auto text = FM.getTextPath("");
        // Load model and texture
        auto modI = FM.getFacade()->getModel(mod,text);

        LM.addComponent<CRender>(l, CRender{ 1, 1, 1, 255, 255, 255, 255, RenderObjectType::MODEL_3D, modI});

        int st = infoL["strength"];
        float r = infoL["r"];
        float g = infoL["g"];
        float b = infoL["b"];
        LM.addComponent<CLight>(l, r, g, b, st);

        vec3D<float> pos { infoL["x"], infoL["y"], infoL["z"] };
        LM.addComponent<CPhysics>(l, CPhysics{.position = pos});
    }

    void createNavmesh(json const& data) {
        if (data.is_null()) return;

        auto& nm = LM.getSinglentonCMP<CNavMesh>();
        nm.vertices.reserve(512);
        nm.polygons.reserve(512);
        std::vector<json> ver = data["vertices"].get<std::vector<json>>();
        std::vector<json> fac = data["polygons"].get<std::vector<json>>();

        // 1. Cargar vértices
        nm.vertices.clear();
        std::unordered_map<Point3D_t, int, PointHasher> uniqueVerts;
        std::vector<int> vertexRemap;  // Map from original index to deduplicated index

        for (const auto& vertex : ver) {
            Point3D_t p{vertex[0], vertex[1], vertex[2]};
            auto it = uniqueVerts.find(p);
            if (it != uniqueVerts.end()) {
                vertexRemap.push_back(it->second);
            } else {
                int newIndex = static_cast<int>(nm.vertices.size());
                nm.vertices.push_back(p);
                uniqueVerts[p] = newIndex;
                vertexRemap.push_back(newIndex);
            }
        }


        // 2. Inicializar polígonos
        nm.polygons.clear();
        nm.polygons.resize(fac.size());

        for (size_t i = 0; i < fac.size(); ++i) {
            auto const& polyJ = fac[i];
            Polygon& P = nm.polygons[i];

            auto idxs = polyJ["verts"];
            for (int j = 0; j < 3; ++j) {
                int originalIdx = idxs[j];
                P.vertices[j] = vertexRemap[originalIdx];
            }

            P.level = polyJ.contains("level") ? polyJ["level"].get<float>() : 0.0f;
            P.room  = polyJ.contains("room")  ? polyJ["room"].get<float>()  : 0.0f;

            const Point3D_t& v0 = nm.vertices[P.vertices[0]];
            const Point3D_t& v1 = nm.vertices[P.vertices[1]];
            const Point3D_t& v2 = nm.vertices[P.vertices[2]];

            P.center.x = (v0.x + v1.x + v2.x) / 3.0f;
            P.center.y = (v0.y + v1.y + v2.y) / 3.0f;
            P.center.z = (v0.z + v1.z + v2.z) / 3.0f;
        }

        // 3. Conectar vecinos (sólo si tienen el mismo level)
        std::unordered_map<Edge, std::pair<size_t, int>, EdgeHasher> edge_map;

        for (size_t i = 0; i < nm.polygons.size(); ++i) {
            Polygon& polygon = nm.polygons[i];
            for (int j = 0; j < 3; ++j) {
                int a = polygon.vertices[j];
                int b = polygon.vertices[(j + 1) % 3];
                Edge e(a, b);

                auto it = edge_map.find(e);
                if (it == edge_map.end()) {
                    edge_map[e] = {i, j};
                } else {
                    size_t otherIdx = it->second.first;
                    int otherEdgeIdx = it->second.second;

                    Polygon& neighborPoly = nm.polygons[otherIdx];

                    // Solo conectar si están en el mismo nivel
                    if (polygon.level == neighborPoly.level) {
                        polygon.neighbors[j] = static_cast<int>(otherIdx);
                        neighborPoly.neighbors[otherEdgeIdx] = static_cast<int>(i);
                    }
                }
            }
        }
    }



private:
    LevelManager& LM;
    FacadeMan& FM;
};