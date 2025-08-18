#include "Tile.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <iostream>
#include <vector>
#include <string>

static SDL_Texture* tryLoadTexture(SDL_Renderer* renderer, const std::string& path) {
    SDL_Texture* tex = IMG_LoadTexture(renderer, path.c_str());
    if (!tex) {
        std::cerr << "[Tile] IMG_LoadTexture FAILED: " << path
                  << " | " << IMG_GetError() << "\n";
    }
    return tex;
}

static std::string joinPath(const std::string& a, const std::string& b) {
    if (a.empty()) return b;
    char sep = '/';
#ifdef _WIN32
    sep = '\\';
#endif
    if (a.back() == '/' || a.back() == '\\') return a + b;
    return a + sep + b;
}

Tile::Tile() : tex(nullptr), ch('\0'), posX(0), posY(0), sizePx(40) {}

Tile::~Tile() {
    if (tex) SDL_DestroyTexture(tex);
}

bool Tile::set(SDL_Renderer* renderer, char letter, int x, int y, int sizePx_) {
    ch = (letter >= 'a' && letter <= 'z') ? char(letter - 'a' + 'A') : letter;
    posX = x; posY = y; sizePx = sizePx_;

    if (tex) { SDL_DestroyTexture(tex); tex = nullptr; }

    std::string relFile = std::string("assets/tile_") + ch + ".png";

    std::vector<std::string> candidates;
    candidates.push_back(relFile);

    char* basePathC = SDL_GetBasePath();
    if (basePathC) {
        std::string base(basePathC);
        SDL_free(basePathC);
        candidates.push_back(joinPath(base, relFile));              
        candidates.push_back(joinPath(base, std::string("../") + relFile)); 
    }

    candidates.push_back(std::string("../") + relFile);

    for (const auto& p : candidates) {
        tex = tryLoadTexture(renderer, p);
        if (tex) break;
    }

    if (!tex) {
        std::cerr << "[Tile] All attempts failed for letter '" << ch << "'. "
                  << "Tile will render as a red box (fallback).\n";
        return false; 
    }
    return true;
}

void Tile::render(SDL_Renderer* renderer) const {
    SDL_Rect dst = { posX, posY, sizePx, sizePx };

    SDL_SetRenderDrawColor(renderer, 238, 229, 200, 255); 
    SDL_RenderFillRect(renderer, &dst);
    SDL_SetRenderDrawColor(renderer, 160, 140, 120, 255);
    SDL_RenderDrawRect(renderer, &dst);

    if (tex) {
        SDL_RenderCopy(renderer, tex, nullptr, &dst);
    } else {
        SDL_SetRenderDrawColor(renderer, 200, 40, 40, 255);
        SDL_RenderFillRect(renderer, &dst);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderDrawRect(renderer, &dst);
    }
}


void Tile::setPosition(int x, int y) { posX = x; posY = y; }

bool Tile::hitTest(int px, int py) const {
    return px >= posX && px < posX + sizePx && py >= posY && py < posY + sizePx;
}
