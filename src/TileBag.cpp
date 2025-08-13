#include "TileBag.h"
#include <iostream>
#include <ctime>

static inline char toUpperLetter(char c) {
    if (c >= 'a' && c <= 'z') return char(c - 'a' + 'A');
    return c;
}

TileBag::TileBag(SDL_Renderer* renderer)
    : renderer(renderer),
      rng(static_cast<unsigned>(std::time(nullptr))) {
    // Load toàn bộ texture A..Z một lần
    for (char c = 'A'; c <= 'Z'; ++c) {
        textures[c] = loadLetterTexture(c);
        if (!textures[c]) {
            std::cerr << "Warning: missing texture for letter " << c << "\n";
        }
    }
    // Nạp túi chữ: dùng bản đơn giản (mỗi chữ 2 cái) để test
    fillBagSimple();
}

TileBag::~TileBag() {
    for (auto &kv : textures) {
        if (kv.second) SDL_DestroyTexture(kv.second);
    }
}

SDL_Texture* TileBag::loadLetterTexture(char letter) {
    letter = toUpperLetter(letter);
    std::string path = "assets/tile_";
    path.push_back(letter);
    path += ".png";
    SDL_Texture* tex = IMG_LoadTexture(renderer, path.c_str());
    if (!tex) {
        std::cerr << "IMG_LoadTexture failed: " << path << " | " << IMG_GetError() << "\n";
    }
    return tex;
}

void TileBag::fillBagSimple() {
    // Đơn giản: mỗi chữ 2 cái để test
    for (char c = 'A'; c <= 'Z'; ++c) {
        bag.push_back(c);
        bag.push_back(c);
    }
}

char TileBag::drawRandomTile() {
    if (bag.empty()) return '\0';
    std::uniform_int_distribution<int> dist(0, static_cast<int>(bag.size()) - 1);
    int idx = dist(rng);
    char ch = bag[idx];
    bag.erase(bag.begin() + idx);
    return ch;
}

SDL_Texture* TileBag::getTileTexture(char letter) const {
    auto it = textures.find(toUpperLetter(letter));
    if (it == textures.end()) return nullptr;
    return it->second;
}
