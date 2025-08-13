#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <iostream>
#include <vector>
#include <string>

#include "src/include/Start.h"
#include "src/include/Board.h"
#include "src/include/TileBag.h"
#include "src/include/Player.h"
#include "src/include/Dictionary.h"    

static void renderBoardLetters(SDL_Renderer* renderer, const Board& board, const TileBag& bag) {
    const auto& g = board.getGrid();
    for (int r = 0; r < Board::SIZE; ++r) {
        for (int c = 0; c < Board::SIZE; ++c) {
            char ch = g[r][c];
            if (ch == '.') continue;
            SDL_Texture* t = bag.getTileTexture(ch);
            if (!t) continue;
            SDL_Rect dst{ c * Board::CELL, r * Board::CELL, Board::CELL, Board::CELL };
            SDL_RenderCopy(renderer, t, nullptr, &dst);
        }
    }
}

int main(int, char**) {
    // ---------- SDL init ----------
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL init failed: " << SDL_GetError() << "\n";
        return 1;
    }
    if ((IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG) == 0) {
        std::cerr << "IMG init failed: " << IMG_GetError() << "\n";
        SDL_Quit(); return 1;
    }

    // Tăng chiều cao cửa sổ để có khu vực rack (720)
    SDL_Window* window = SDL_CreateWindow(
        "Scrabble SDL",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        600, 720, SDL_WINDOW_SHOWN
    );
    if (!window) {
        std::cerr << "CreateWindow failed: " << SDL_GetError() << "\n";
        IMG_Quit(); SDL_Quit(); return 1;
    }
    SDL_Renderer* renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );
    if (!renderer) {
        std::cerr << "CreateRenderer failed: " << SDL_GetError() << "\n";
        SDL_DestroyWindow(window); IMG_Quit(); SDL_Quit(); return 1;
    }

    // ---------- Start screen ----------
    {
        StartScreen start(renderer);
        bool stay = true;
        while (stay) {
            SDL_Event e;
            while (SDL_PollEvent(&e)) {
                if (e.type == SDL_QUIT) {
                    SDL_DestroyRenderer(renderer);
                    SDL_DestroyWindow(window);
                    IMG_Quit(); SDL_Quit();
                    return 0;
                }
                if (e.type == SDL_MOUSEBUTTONDOWN) stay = false;
            }
            start.display();
            SDL_Delay(10);
        }
    }

    // ---------- Game init ----------
    Board board(renderer);         // vẽ board.png 600x600 tại (0,0)
    TileBag bag(renderer);         // load textures A..Z + tạo túi
    Player player(600, 720);       // rack nằm dưới

    Dictionary dict;
    dict.loadFromFile("dictionary.txt");

    // Rút 7 tile ban đầu
    for (int i = 0; i < 7; ++i) {
        char ch = bag.drawRandomTile();
        if (!ch) break;
        player.addTile(renderer, ch);
    }

    int p1Score = 0, p2Score = 0;
    int current = 1;

    // Lưu các chữ vừa đặt trong lượt (để ESC/invalid trả về rack)
    std::vector<char> tempPlacedLetters;

    bool running = true;
    SDL_Event e;

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = false;

            // --- Drag & Drop từ rack ---
            if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
                player.pickTileAt(e.button.x, e.button.y);
            }
            else if (e.type == SDL_MOUSEMOTION) {
                player.moveDragging(e.motion.x, e.motion.y);
            }
            else if (e.type == SDL_MOUSEBUTTONUP && e.button.button == SDL_BUTTON_LEFT) {
                if (player.hasDragging()) {
                    int r, c;
                    if (board.pixelToCell(e.button.x, e.button.y, r, c)) {
                        // Thả vào ô board → đặt tạm & bỏ khỏi rack
                        char L = player.draggingLetter();
                        if (board.placeTemp(r, c, L)) {
                            player.removeDraggingFromRack();
                            tempPlacedLetters.push_back(L);
                        } else {
                            // Ô bận → trả về rack
                            player.returnDraggingToRack();
                        }
                    } else {
                        // Ngoài board → trả về rack
                        player.returnDraggingToRack();
                    }
                }
            }

            // --- Hotkeys ---
            if (e.type == SDL_KEYDOWN) {
                if (e.key.keysym.sym == SDLK_ESCAPE) {
                    // Hủy lượt: trả chữ về rack & clear temp
                    board.revertTemp();
                    for (char L : tempPlacedLetters) {
                        player.addTile(renderer, L);
                    }
                    tempPlacedLetters.clear();
                }

                if (e.key.keysym.sym == SDLK_RETURN) {
                    // Chốt lượt: tính điểm & kiểm tra từ điển
                    int turnScore = 0;
                    std::vector<std::string> words;
                    if (board.finalizeMove(dict, turnScore, words)) {
                        if (current == 1) p1Score += turnScore; else p2Score += turnScore;

                        // Rút bù lên 7
                        while (player.getCount() < 7) {
                            char ch = bag.drawRandomTile();
                            if (!ch) break;
                            player.addTile(renderer, ch);
                        }

                        tempPlacedLetters.clear();
                        std::cout << "[OK] Player " << current << " +" << turnScore << " pts. Words: ";
                        for (auto& w : words) std::cout << w << " ";
                        std::cout << "\nP1=" << p1Score << "  P2=" << p2Score << "\n";

                        current = (current == 1 ? 2 : 1);
                    } else {
                        // Không hợp lệ → trả chữ về rack & clear temp
                        board.revertTemp();
                        for (char L : tempPlacedLetters) {
                            player.addTile(renderer, L);
                        }
                        tempPlacedLetters.clear();
                        std::cout << "[INVALID] Move rejected.\n";
                    }
                }
            }
        }

        // ---------- Render ----------
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // board 600x600 (không present)
        board.display();

        // vẽ các chữ trên lưới
        renderBoardLetters(renderer, board, bag);

        // vẽ rack dưới
        player.render(renderer);

        // present cuối frame
        SDL_RenderPresent(renderer);

        SDL_Delay(10);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit(); SDL_Quit();
    return 0;
}
