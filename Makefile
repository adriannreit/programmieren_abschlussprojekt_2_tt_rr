CXX = g++
CXXFLAGS = -Wall -Werror -Wno-error=sign-compare -Wno-error=narrowing -std=c++17 -O2
INCLUDES = -Ithirdparty/eigen-5.0.1 -Ithirdparty/MCIGraph_lib

SRC = src/main.cpp src/structure.cpp src/solver.cpp src/optimizer.cpp
TARGET = build/app

all: $(TARGET)

$(TARGET): $(SRC)
	@if not exist build mkdir build
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SRC) -o $(TARGET)

clean:
	@if exist build rmdir /s /q build