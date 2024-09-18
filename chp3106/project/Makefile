# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -Iinclude -std=c++11 -Wall `pkg-config --cflags opencv4`

# Linker flags
LDFLAGS = `pkg-config --libs opencv4` -ljsoncpp

# Source files
SRCS = src/source.cpp src/constructors.cpp main.cpp

# Object files
OBJS = $(SRCS:.cpp=.o)

# Executable name
EXEC = test.exe

# Default target
all: $(EXEC)

# Link object files to create the executable
$(EXEC): $(OBJS)
    $(CXX) $(OBJS) -o $(EXEC) $(LDFLAGS)

# Compile source files into object files
%.o: %.cpp
    $(CXX) $(CXXFLAGS) -c $< -o $@

# Clean up build files
clean:
    rm -f $(OBJS) $(EXEC)

# Phony targets
.PHONY: all clean