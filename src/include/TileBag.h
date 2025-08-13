#ifndef TILEBAG_H
#define TILEBAG_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <map>
#include <vector>
#include <random>

class TileBag {
public:
    explicit TileBag(SDL_Renderer* renderer);
    ~TileBag();

    // Rút ngẫu nhiên 1 chữ từ túi; trả về '\0' nếu hết
    char drawRandomTile();

    // Lấy texture của 1 chữ đã load sẵn (nullptr nếu chưa có)
    SDL_Texture* getTileTexture(char letter) const;

    bool empty() const { return bag.empty(); }

private:
    SDL_Renderer* renderer;
    std::map<char, SDL_Texture*> textures; // 'A'..'Z' -> texture
    std::vector<char> bag;                 // túi chữ để rút
    std::mt19937 rng;

    SDL_Texture* loadLetterTexture(char letter); // load assets/tile_<letter>.png
    void fillBagSimple();                        // nạp số lượng mẫu cho test
};

#endif
