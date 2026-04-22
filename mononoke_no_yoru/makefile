# Variables
CXX = g++
CXXFLAGS = -std=c++23 -Wall -Wextra -Wpedantic -Ilib -Isrc -Ifmod/api/studio/inc -Ifmod/api/core/inc -Ilib/imgui/src -Ilib/glad/src -Ilib/glad/include/glad -Ilib/glad/include/KHR -I/usr/include/freetype2 
LDFLAGS = -lraylib -lglfw -lassimp -lfreetype -lGL -fsanitize=address -DPLATFORM=Desktop -DUSE_GLFW=ON \
-Lfmod/api/core/lib/x86_64 -L fmod/api/studio/lib/x86_64 -lfmod -lfmodstudio \
-Wl,-rpath=$(PWD)/fmod/api/core/lib/x86_64 -Wl,-rpath=$(PWD)/fmod/api/studio/lib/x86_64
SRC_DIR = src
OBJ_DIR = obj
BIN = game

# Agregar directorios adicionales para buscar fuentes
SRC_SUBDIRS = $(SRC_DIR) $(SRC_DIR)/game/scene $(SRC_DIR)/game/utils $(SRC_DIR)/engine $(SRC_DIR)/game/sys $(SRC_DIR)/game/sys/menu $(SRC_DIR)/game/sys/inventory $(SRC_DIR)/engine/render $(SRC_DIR)/rendergl/src $(SRC_DIR)/rendergl/src/resources $(SRC_DIR)/rendergl/src/sceneTree $(SRC_DIR)/rendergl/src/sceneTree/entities

# Buscar automáticamente todos los archivos .cpp en los directorios especificados
SOURCES = $(foreach dir, $(SRC_SUBDIRS), $(wildcard $(dir)/*.cpp))

# Generar los objetos correspondientes
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SOURCES))

# Archivos de ImGui (compilando los .cpp de imgui)
IMGUI_SOURCES = $(wildcard lib/imgui/src/*.cpp)
IMGUI_OBJECTS = $(patsubst lib/imgui/src/%.cpp, $(OBJ_DIR)/imgui/%.o, $(IMGUI_SOURCES))

# Archivos de GLAD 
GLAD_SOURCES = lib/glad/src/glad.c
GLAD_OBJECTS = $(OBJ_DIR)/glad.o

# Regla principal
$(BIN): $(OBJECTS) $(IMGUI_OBJECTS) $(GLAD_OBJECTS)
	$(CXX) -g -o $@ $^ $(LDFLAGS)

# Regla para compilar archivos del juego
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR) $(OBJ_DIR)/engine $(OBJ_DIR)/game/utils $(OBJ_DIR)/game/scene $(OBJ_DIR)/game/sys $(OBJ_DIR)/game/sys/menu $(OBJ_DIR)/game/sys/inventory $(OBJ_DIR)/engine/render $(OBJ_DIR)/rendergl/src $(OBJ_DIR)/rendergl/src/resources $(OBJ_DIR)/rendergl/src/sceneTree $(OBJ_DIR)/rendergl/src/sceneTree/entities
	$(CXX) $(CXXFLAGS) -g -c $< -o $@

# Regla para compilar archivos de ImGui
$(OBJ_DIR)/imgui/%.o: lib/imgui/src/%.cpp | $(OBJ_DIR)/imgui
	$(CXX) $(CXXFLAGS) -g -c $< -o $@

# Regla para compilar archivos de glad
$(OBJ_DIR)/glad.o: $(GLAD_SOURCES)
	$(CXX) $(CXXFLAGS) -g -c $< -o $@

# Crear directorios si no existen
$(OBJ_DIR):
	@echo "Creating directory: $(OBJ_DIR)"
	mkdir -p $@

$(OBJ_DIR)/imgui:
	@echo "Creating directory: $(OBJ_DIR)/imgui"
	mkdir -p $@

$(OBJ_DIR)/glad:
	@echo "Creating directory: $(OBJ_DIR)/glad"
	mkdir -p $@

$(OBJ_DIR)/game/scene:
	@echo "Creating directory: $(OBJ_DIR)/game/scene"
	mkdir -p $@

$(OBJ_DIR)/engine:
	@echo "Creating directory: $(OBJ_DIR)/engine"
	mkdir -p $@

$(OBJ_DIR)/game/utils:
	@echo "Creating directory: $(OBJ_DIR)/game/utils"
	mkdir -p $@

$(OBJ_DIR)/game/sys:
	@echo "Creating directory: $(OBJ_DIR)/game/sys"
	mkdir -p $@

$(OBJ_DIR)/game/sys/menu:
	@echo "Creating directory: $(OBJ_DIR)/game/sys/menu"
	mkdir -p $@

$(OBJ_DIR)/game/sys/inventory:
	@echo "Creating directory: $(OBJ_DIR)/game/sys/inventory"
	mkdir -p $@

$(OBJ_DIR)/engine/render:
	@echo "Creating directory: $(OBJ_DIR)/engine/render"
	mkdir -p $@

$(OBJ_DIR)/rendergl/src:
	@echo "Creating directory: $(OBJ_DIR)/rendergl/src"
	mkdir -p $@

$(OBJ_DIR)/rendergl/src/resources:
	@echo "Creating directory: $(OBJ_DIR)/rendergl/src/resources"
	mkdir -p $@

$(OBJ_DIR)/rendergl/src/sceneTree:
	@echo "Creating directory: $(OBJ_DIR)/rendergl/src/sceneTree"
	mkdir -p $@

$(OBJ_DIR)/rendergl/src/sceneTree/entities:
	@echo "Creating directory: $(OBJ_DIR)/rendergl/src/sceneTree/entities"
	mkdir -p $@

# Dependencia de ImGui
.PHONY: imgui
imgui:
	$(MAKE) -C lib/imgui

# Dependencia de glad
.PHONY: glad
glad:
	$(MAKE) -C lib/glad

# Limpiar archivos generados
.PHONY: clean cleanall
clean:
	rm -rf $(OBJ_DIR)

cleanall: clean
	rm -f $(BIN)

# Recompilar todo
.PHONY: redoo
redoo:
	rm -rf $(OBJ_DIR)
	$(MAKE) 