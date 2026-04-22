#include "engine/gamengine.h"
#include "engine/fmodse.h"
int main(){

    GameEngine partida{};
    try {
        partida.run();
    } catch(std::exception const& e) { 
        std::cerr << "[EXCEPTION]: "  << "\n";
        std::cerr << "  " << e.what() << "\n\n";
    }
    return 0;    
}