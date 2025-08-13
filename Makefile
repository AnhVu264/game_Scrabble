# Compiler
CXX = g++
CXXFLAGS = -std=c++11 -I./src/include

# Linker flags
LDFLAGS = -L/mingw64/lib -lmingw32 -lSDL2main -lSDL2 -lSDL2_image

# Source files
SRC = main.cpp \
      src/Board.cpp \
      src/Player.cpp \
      src/Start.cpp \
      src/Tile.cpp \
      src/TileBag.cpp \
      src/Dictionary.cpp

# Object files
OBJ = $(SRC:.cpp=.o)

# Output binary
TARGET = main.exe

# Build
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean
clean:
	del /Q $(OBJ) $(TARGET) 2>nul || rm -f $(OBJ) $(TARGET)
