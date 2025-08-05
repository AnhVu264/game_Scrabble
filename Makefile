CXX = g++
CXXFLAGS = -std=c++11 -I./src/include
SRC = main.cpp src/TileBag.cpp src/Dictionary.cpp src/Board.cpp src/Player.cpp
OBJ = $(SRC:.cpp=.o)

all: main.exe

main.exe: $(SRC)
	$(CXX) $(CXXFLAGS) -o $@ $^

clean:
	del /Q *.o *.exe 2>nul || echo No files to delete