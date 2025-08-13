#include "Player.h"
#include <iostream>
Player::Player(int screenW, int screenH)
    : screenW(screenW), screenH(screenH),
      rackY(620), draggingIndex(-1), offsetX(0), offsetY(0) {}

void Player::addTile(SDL_Renderer* renderer, char letter) {
    Tile t; // dùng default ctor
    char up = (letter >= 'a' && letter <= 'z') ? char(letter - 'a' + 'A') : letter;

    // nếu Tile cũ của bạn có hàm set(renderer, letter, x, y, size)
    // và bên trong tự load "assets/tile_<LETTER>.png"
    if (!t.set(renderer, up, 0, 0, 40)) {
        std::cerr << "[Player] set() failed for letter " << up << "\n";
    }

    rack.push_back(t);
    layoutRack();
}



void Player::layoutRack() {
    int n = (int)rack.size();
    int spacing = 45;
    int totalW = n * spacing;
    int startX = (screenW - totalW) / 2;
    for (int i = 0; i < n; ++i) {
        rack[i].setPosition(startX + i * spacing, rackY);
    }
}

void Player::render(SDL_Renderer* renderer) {
    // nền khu vực rack
    SDL_Rect bar = { 0, rackY - 10, screenW, 110 };
    SDL_SetRenderDrawColor(renderer, 230,230,230,255);
    SDL_RenderFillRect(renderer, &bar);

    // vẽ khung slot để dễ debug
    int n = (int)rack.size();
    int spacing = 45;
    int startX = (screenW - n*spacing)/2;
    SDL_SetRenderDrawColor(renderer, 180,180,180,255);
    for (int i=0;i<n;i++){
        SDL_Rect slot{ startX + i*spacing, rackY, 40, 40 };
        SDL_RenderDrawRect(renderer, &slot);
    }

    // vẽ tile
    for (auto &t : rack) t.render(renderer);
}

bool Player::pickTileAt(int mx, int my) {
    for (int i = (int)rack.size() - 1; i >= 0; --i) {
        if (rack[i].hitTest(mx, my)) {
            draggingIndex = i;
            offsetX = mx - rack[i].x();
            offsetY = my - rack[i].y();
            return true;
        }
    }
    return false;
}

void Player::moveDragging(int mx, int my) {
    if (draggingIndex < 0) return;
    rack[draggingIndex].setPosition(mx - offsetX, my - offsetY);
}

void Player::removeDraggingFromRack() {
    if (draggingIndex < 0) return;
    rack.erase(rack.begin() + draggingIndex);
    draggingIndex = -1;
    layoutRack();
}

void Player::returnDraggingToRack() {
    if (draggingIndex < 0) return;
    layoutRack();   // trả tile đang kéo về layout chuẩn
    draggingIndex = -1;
}

char Player::draggingLetter() const {
    if (draggingIndex < 0) return '\0';
    return rack[draggingIndex].letter();
}
