# -------- Tools --------
CXX      := g++

# -------- Paths --------
EIGEN_DIR    := thirdparty/eigen-5.0.1
MCIGRAPH_DIR := thirdparty/MCIGraph_lib
RAYLIB_DIR   := $(MCIGRAPH_DIR)/thirdparty/raylib-5.0/src

BUILD_DIR    := build
TARGET       := $(BUILD_DIR)/app.exe

# -------- Sources / Objects --------
SRCS := src/main.cpp src/structure.cpp src/solver.cpp src/optimizer.cpp src/gui.cpp
OBJS := $(patsubst src/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))

# -------- Flags --------
CXXFLAGS := -Wall -Werror -Wno-error=sign-compare -Wno-error=narrowing -std=c++17 -O2
INCLUDES := -Isrc -I$(EIGEN_DIR) -I$(MCIGRAPH_DIR) -I$(RAYLIB_DIR)

LDFLAGS  := -L$(RAYLIB_DIR) -static -static-libgcc -static-libstdc++
LDLIBS   := -lraylib -lgdi32 -lwinmm -lopengl32 -lpthread

# -------- Targets --------
.PHONY: all clean run

all: $(TARGET)

# Linken
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) $(LDFLAGS) $(LDLIBS) -o $@

# Kompilieren der einzelnen .cpp-Dateien
$(BUILD_DIR)/%.o: src/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# build-Ordner anlegen (Windows-kompatibel)
$(BUILD_DIR):
	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"

# Aufräumen
clean:
	@if exist "$(BUILD_DIR)" rmdir /S /Q "$(BUILD_DIR)"

# Bauen und direkt starten
run: all
	"$(TARGET)"