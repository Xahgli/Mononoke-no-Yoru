# Variables
CXX = g++
CXXFLAGS = -std=c++23 -Wall -Wextra -Wpedantic
SRC_DIR = src
OBJ_DIR = ../../obj/imgui

# Archivos de ImGui
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SOURCES))

# Regla principal
all: $(OBJECTS)

# Regla para compilar archivos de ImGui
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Crear directorios si no existen
$(OBJ_DIR):
	mkdir -p $@

# Limpiar archivos generados
.PHONY: clean
clean:
	rm -rf $(OBJ_DIR)
