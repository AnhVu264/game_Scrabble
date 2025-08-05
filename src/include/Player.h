#ifndef PLAYER_H
#define PLAYER_H

#include "Tile.h"
#include "TileBag.h"
#include <vector>
#include <string>

class Player {
public:
    Player();
    void drawTiles(TileBag& bag, int count = 7);
    bool hasTilesForWord(const std::string& word) const;
    bool hasTilesForWordWithBoard(const std::string& word, const std::vector<std::vector<char>>& board, int x, int y, bool horizontal) const;
    void useTilesForWord(const std::string& word);
    void useTilesForWordWithBoard(const std::string& word, const std::vector<std::vector<char>>& board, int x, int y, bool horizontal);
    void displayTiles() const;
    std::vector<char> getTiles() const;
    int getTileCount() const;

private:
    std::vector<Tile> tiles;
};

#endif 