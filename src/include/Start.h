#ifndef START_H
#define START_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <string>

class StartScreen {
public:
    StartScreen(SDL_Renderer* renderer);
    ~StartScreen();

    void display() const;   // Vẽ ảnh start
    bool handleEvents();    // Xử lý sự kiện, trả false nếu thoát

private:
    SDL_Renderer* renderer; // Renderer chung
    SDL_Texture* startTexture; // Texture chứa ảnh start.png
    bool isRunning;         // Trạng thái màn hình start
};

#endif
