#ifndef TILE_H
#define TILE_H

struct Tile {
    char letter;
    int value;
    Tile(char l, int v) : letter(l), value(v) {}
};

#endif 