# Orden para compilar la libreria imgui
make imgui
# Compilar src/ y enlazar todos los .o en ./game
make

# Ejecutar el juego
./game

# Limpiar 
make clean
make cleanall
