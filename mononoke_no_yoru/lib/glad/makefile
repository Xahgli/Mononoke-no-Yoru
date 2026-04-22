# Variables
CXX = g++
CXXFLAGS = -std=c++23 -Wall -Wextra -Wpedantic -I../glad/include -I../glad/include/glad -I../glad/include/KHR
SRC_DIR = src
OBJ_DIR = ../../obj/glad

# Archivos de GLAD
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SOURCES))

# Regla principal
all: $(OBJECTS)

# Regla para compilar archivos de GLAD
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Crear directorios si no existen
$(OBJ_DIR):
	mkdir -p $@

# Limpiar archivos generados
.PHONY: clean
clean:
	rm -rf $(OBJ_DIR)
