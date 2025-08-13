#include "Start.h"
#include <iostream>

StartScreen::StartScreen(SDL_Renderer* renderer)
    : renderer(renderer), startTexture(nullptr), isRunning(true) 
{
    SDL_Surface* surface = IMG_Load("assets/start.png");
    if (!surface) {
        std::cerr << "Không thể nạp assets/start.png: " << IMG_GetError() << std::endl;
        return;
    }
    startTexture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);

    if (!startTexture) {
        std::cerr << "Không thể tạo texture: " << SDL_GetError() << std::endl;
    }
}

StartScreen::~StartScreen() {
    if (startTexture) {
        SDL_DestroyTexture(startTexture);
        startTexture = nullptr;
    }
}

void StartScreen::display() const {
    if (!renderer || !startTexture) return;

    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, startTexture, nullptr, nullptr);
    SDL_RenderPresent(renderer);
}

bool StartScreen::handleEvents() {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT) {
            isRunning = false;
        }
        if (e.type == SDL_MOUSEBUTTONDOWN) {
            isRunning = false; // Click chuột để vào game
        }
    }
    return isRunning;
}
