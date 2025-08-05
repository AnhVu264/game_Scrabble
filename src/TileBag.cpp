#include "TileBag.h"
#include <algorithm>
#include <ctime>
#include <stdexcept>

TileBag::TileBag() : rng(std::random_device{}()) {
    // Khởi tạo túi tile với số lượng và điểm số chuẩn Scrabble (ví dụ)
    std::vector<std::pair<char, int>> tileData = {
        {'A', 1}, {'B', 3}, {'C', 3}, {'D', 2}, {'E', 1},
        {'F', 4}, {'G', 2}, {'H', 4}, {'I', 1}, {'J', 8},
        {'K', 5}, {'L', 1}, {'M', 3}, {'N', 1}, {'O', 1},
        {'P', 3}, {'Q', 10}, {'R', 1}, {'S', 1}, {'T', 1},
        {'U', 1}, {'V', 4}, {'W', 4}, {'X', 8}, {'Y', 4}, {'Z', 10}
    };
    // Số lượng mỗi chữ cái (ví dụ, bạn có thể chỉnh lại cho đúng chuẩn)
    std::vector<int> tileCounts = {
        9, 2, 2, 4, 12, 2, 3, 2, 9, 1, 1, 4, 2, 6, 8, 2, 1, 6, 4, 6, 4, 2, 2, 1, 2, 1
    };
    for (size_t i = 0; i < tileData.size(); ++i) {
        for (int j = 0; j < tileCounts[i]; ++j) {
            tiles.emplace_back(tileData[i].first, tileData[i].second);
        }
    }
    std::shuffle(tiles.begin(), tiles.end(), rng);
}

Tile TileBag::drawTile() {
    if (tiles.empty()) throw std::out_of_range("No more tiles");
    Tile t = tiles.back();
    tiles.pop_back();
    return t;
}

bool TileBag::isEmpty() const {
    return tiles.empty();
}

int TileBag::size() const {
    return tiles.size();
} 