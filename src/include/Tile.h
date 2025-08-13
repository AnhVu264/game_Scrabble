#ifndef TILE_H
#define TILE_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <string>

// Tile tự quản lý texture chữ cái (assets/tile_<LETTER>.png)
class Tile {
public:
    Tile();
    ~Tile();

    // set config + load texture 1 lần
    // sizePx: kích thước khi vẽ (thường 40 trên board, ~40 trên rack)
    bool set(SDL_Renderer* renderer, char letter, int x, int y, int sizePx);

    void render(SDL_Renderer* renderer) const;
    void setPosition(int x, int y);
    bool hitTest(int px, int py) const;

    // getters
    int x() const { return posX; }
    int y() const { return posY; }
    int size() const { return sizePx; }
    char letter() const { return ch; }

private:
    SDL_Texture* tex;
    char ch;
    int posX, posY;
    int sizePx;
};

#endif
