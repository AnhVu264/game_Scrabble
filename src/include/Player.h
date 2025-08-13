#ifndef PLAYER_H
#define PLAYER_H

#include <SDL2/SDL.h>
#include <vector>
#include "Tile.h"

class Player {
public:
    Player(int screenW, int screenH);

    // Rack API
    void addTile(SDL_Renderer* renderer, char letter);
    void render(SDL_Renderer* renderer);
    int  getCount() const { return (int)rack.size(); }

    // Drag & drop
    bool pickTileAt(int mx, int my);  // bắt đầu kéo nếu trúng tile
    void moveDragging(int mx, int my);
    void removeDraggingFromRack();    // khi thả hợp lệ lên board
    void returnDraggingToRack();      // thả không hợp lệ -> trả về rack
    bool hasDragging() const { return draggingIndex >= 0; }
    char draggingLetter() const;

    // Sắp xếp rack
    void layoutRack();

private:
    int screenW, screenH;
    int rackY;                // Y của rack (dưới board)
    std::vector<Tile> rack;
    int draggingIndex;        // index tile đang kéo, -1 nếu không kéo
    int offsetX, offsetY;     // offset chuột so với góc trái tile
};

#endif
