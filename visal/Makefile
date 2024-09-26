# Compiler
CXX = g++
CXXFLAGS = -std=c++17 -Wall -g `pkg-config --cflags opencv4 jsoncpp`
LDFLAGS = `pkg-config --libs opencv4 jsoncpp` -ljsoncpp

# Directories
INCLUDE_DIR = include
SRC_DIR = src

# Source files and object files
SRC_FILES = $(SRC_DIR)/constructors.cpp $(SRC_DIR)/nonmem.cpp $(SRC_DIR)/object.cpp $(SRC_DIR)/pointvec.cpp $(SRC_DIR)/ray.cpp $(SRC_DIR)/screen.cpp $(SRC_DIR)/source.cpp $(SRC_DIR)/color.cpp main.cpp
# SRC_FILES = $(SRC_DIR)/constructors.cpp $(SRC_DIR)/source.cpp main.cpp
OBJ_FILES = $(SRC_FILES:.cpp=.o)

# Executable
TARGET = output.exe

# Build target
all: $(TARGET)

# Rule to link the final executable
$(TARGET): $(OBJ_FILES)
	$(CXX) $(OBJ_FILES) -o $(TARGET) $(LDFLAGS)

# Rule to compile source files into object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

# Clean rule
clean:
	rm -f $(OBJ_FILES) $(TARGET)
