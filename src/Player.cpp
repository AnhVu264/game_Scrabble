#include "Player.h"
#include "TileBag.h"
#include <iostream>
#include <algorithm>
#include <cctype>

Player::Player() {}

void Player::drawTiles(TileBag& bag, int count) {
    while (tiles.size() < 7 && !bag.isEmpty() && count > 0) {
        tiles.push_back(bag.drawTile());
        count--;
    }
}

bool Player::hasTilesForWord(const std::string& word) const {
    std::vector<char> availableTiles;
    for (const auto& tile : tiles) {
        availableTiles.push_back(tile.letter);
    }
    
    std::string upperWord = word;
    std::transform(upperWord.begin(), upperWord.end(), upperWord.begin(), ::toupper);
    
    for (char c : upperWord) {
        auto it = std::find(availableTiles.begin(), availableTiles.end(), c);
        if (it == availableTiles.end()) {
            return false;
        }
        availableTiles.erase(it);
    }
    return true;
}

bool Player::hasTilesForWordWithBoard(const std::string& word, const std::vector<std::vector<char>>& board, int x, int y, bool horizontal) const {
    std::vector<char> availableTiles;
    for (const auto& tile : tiles) {
        availableTiles.push_back(tile.letter);
    }
    
    std::string upperWord = word;
    std::transform(upperWord.begin(), upperWord.end(), upperWord.begin(), ::toupper);
    
    // Kiểm tra từng ký tự trong từ
    for (size_t i = 0; i < upperWord.size(); ++i) {
        char neededChar = upperWord[i];
        
        // Tính toán vị trí trên bảng
        int boardRow, boardCol;
        if (horizontal) {
            boardRow = x;
            boardCol = y + i;
        } else {
            boardRow = x + i;
            boardCol = y;
        }
        
        // Kiểm tra xem có chữ cái đã có trên bảng không
        if (boardRow >= 0 && boardRow < 15 && boardCol >= 0 && boardCol < 15) {
            char boardChar = board[boardRow][boardCol];
            if (boardChar != '.' && boardChar == neededChar) {
                // Chữ cái này đã có trên bảng, không cần dùng từ túi
                continue;
            }
        }
        
        // Chữ cái này cần lấy từ túi
        auto it = std::find(availableTiles.begin(), availableTiles.end(), neededChar);
        if (it == availableTiles.end()) {
            return false;
        }
        availableTiles.erase(it);
    }
    return true;
}

void Player::useTilesForWord(const std::string& word) {
    std::string upperWord = word;
    std::transform(upperWord.begin(), upperWord.end(), upperWord.begin(), ::toupper);
    
    for (char c : upperWord) {
        auto it = std::find_if(tiles.begin(), tiles.end(), 
            [c](const Tile& tile) { return tile.letter == c; });
        if (it != tiles.end()) {
            tiles.erase(it);
        }
    }
}

void Player::useTilesForWordWithBoard(const std::string& word, const std::vector<std::vector<char>>& board, int x, int y, bool horizontal) {
    std::string upperWord = word;
    std::transform(upperWord.begin(), upperWord.end(), upperWord.begin(), ::toupper);
    
    // Chỉ sử dụng chữ cái từ túi cho những ký tự không có trên bảng
    for (size_t i = 0; i < upperWord.size(); ++i) {
        char neededChar = upperWord[i];
        
        // Tính toán vị trí trên bảng
        int boardRow, boardCol;
        if (horizontal) {
            boardRow = x;
            boardCol = y + i;
        } else {
            boardRow = x + i;
            boardCol = y;
        }
        
        // Kiểm tra xem có chữ cái đã có trên bảng không
        if (boardRow >= 0 && boardRow < 15 && boardCol >= 0 && boardCol < 15) {
            char boardChar = board[boardRow][boardCol];
            if (boardChar != '.' && boardChar == neededChar) {
                // Chữ cái này đã có trên bảng, không cần dùng từ túi
                continue;
            }
        }
        
        // Chữ cái này cần lấy từ túi
        auto it = std::find_if(tiles.begin(), tiles.end(), 
            [neededChar](const Tile& tile) { return tile.letter == neededChar; });
        if (it != tiles.end()) {
            tiles.erase(it);
        }
    }
}

void Player::displayTiles() const {
    std::cout << "Your tiles: ";
    for (const auto& tile : tiles) {
        std::cout << tile.letter << "(" << tile.value << ") ";
    }
    std::cout << std::endl;
}

std::vector<char> Player::getTiles() const {
    std::vector<char> result;
    for (const auto& tile : tiles) {
        result.push_back(tile.letter);
    }
    return result;
}

int Player::getTileCount() const {
    return tiles.size();
} 