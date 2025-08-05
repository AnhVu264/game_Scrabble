#ifndef TILEBAG_H
#define TILEBAG_H

#include "Tile.h"
#include <vector>
#include <random>

class TileBag {
public:
    TileBag();
    Tile drawTile();
    bool isEmpty() const;
    int size() const;
private:
    std::vector<Tile> tiles;
    std::mt19937 rng;
};

#endif 