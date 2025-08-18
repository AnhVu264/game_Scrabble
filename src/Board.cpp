#include "Board.h"
#include "Dictionary.h"
#include <iostream>
#include <algorithm>
#include <cctype>
#include <initializer_list>

Board::Board(SDL_Renderer* renderer) : renderer(renderer), boardTexture(nullptr) {
    SDL_Surface* surface = IMG_Load("assets/board.png");
    if (!surface) {
        std::cerr << "Failed to load assets/board.png: " << IMG_GetError() << std::endl;
    } else {
        boardTexture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
        if (!boardTexture) {
            std::cerr << "Failed to create texture: " << SDL_GetError() << std::endl;
        }
    }
    grid.assign(SIZE, std::vector<char>(SIZE, '.'));
    initializeSquareTypes();
    initLetterValues();      
}

Board::~Board() {
    if (boardTexture) SDL_DestroyTexture(boardTexture);
}

void Board::display() const {
    if (!renderer || !boardTexture) return;
    SDL_Rect destRect = {0, 0, BOARD, BOARD};
    SDL_RenderCopy(renderer, boardTexture, nullptr, &destRect);
}

bool Board::placeTemp(int row, int col, char letter) {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) return false;
    if (grid[row][col] != '.') return false; 

    for (auto it=temp.begin(); it!=temp.end(); ++it) {
        if (it->first==row && it->second==col) { temp.erase(it); break; }
    }
    letter = (char)std::toupper((unsigned char)letter);
    grid[row][col] = letter;    
    temp.emplace_back(row,col);  
    return true;
}

void Board::revertTemp() {
    for (auto &p : temp) grid[p.first][p.second] = '.';
    temp.clear();
}

bool Board::finalizeMove(const Dictionary& dict, int& scoreOut, std::vector<std::string>& wordsOut) {
    scoreOut = 0;
    wordsOut.clear();
    if (temp.empty()) return false;

    bool sameRow=true, sameCol=true;
    int r0=temp[0].first, c0=temp[0].second;
    for (auto&p:temp){ if (p.first!=r0) sameRow=false; if (p.second!=c0) sameCol=false; }
    bool horizontal = sameRow || (!sameCol && temp.size()==1); // đặt 1 ô → tạm lấy ngang

    int fixed  = horizontal ? r0 : c0;
    int minIdx = 99, maxIdx = -1;
    for (auto&p:temp){
        int idx = horizontal ? p.second : p.first;
        minIdx = std::min(minIdx, idx);
        maxIdx = std::max(maxIdx, idx);
    }

    int start = minIdx, end = maxIdx;
    contiguousLine(horizontal, fixed, start, end);

    std::string mainWord;
    int mainScore = scoreWordLine(horizontal, fixed, start, end, &dict, &mainWord);
    if (mainScore <= 0 || !dict.isValidWord(mainWord)) {
        revertTemp();
        return false;
    }
    wordsOut.push_back(mainWord);
    scoreOut += mainScore;

    for (auto &p : temp) {
        std::string perpWord;
        int s = scorePerpendicularAt(p.first, p.second, &dict, &perpWord);
        if (s > 0) {
            if (!dict.isValidWord(perpWord)) {
                revertTemp();
                return false;
            }
            wordsOut.push_back(perpWord);
            scoreOut += s;
        }
    }

    temp.clear();
    return true;
}


bool Board::contiguousLine(bool horizontal, int fixed, int& start, int& end) const {
    if (horizontal) {
        int c = start;
        while (c-1>=0 && grid[fixed][c-1] != '.') --c;
        start = c;
        c = end;
        while (c+1<SIZE && grid[fixed][c+1] != '.') ++c;
        end = c;
    } else {
        int r = start;
        while (r-1>=0 && grid[r-1][fixed] != '.') --r;
        start = r;
        r = end;
        while (r+1<SIZE && grid[r+1][fixed] != '.') ++r;
        end = r;
    }
    return true;
}

int Board::scoreWordLine(bool horizontal, int fixed, int start, int end,
                         const Dictionary* dict, std::string* outWord) const
{
    if (start > end) return 0;
    int wordMult = 1;
    int sum = 0;
    std::string w;

    auto isTempCell = [&](int r,int c)->bool{
        for (auto &p : temp) if (p.first==r && p.second==c) return true;
        return false;
    };

    for (int i=start; i<=end; ++i) {
        int r = horizontal ? fixed : i;
        int c = horizontal ? i     : fixed;
        char ch = grid[r][c];
        if (ch=='.') return 0;

        int lv = 0;
        if (std::isalpha((unsigned char)ch)) {
            lv = letterVal[std::toupper((unsigned char)ch) - 'A'];
        }

        int letterScore = lv;
        if (isTempCell(r,c)) {
            switch (bonus[r][c]) {
                case DL: letterScore *= 2; break;
                case TL: letterScore *= 3; break;
                case DW: wordMult *= 2;   break;
                case TW: wordMult *= 3;   break;
                default: break;
            }
        }
        sum += letterScore;
        w.push_back(ch);
    }

    if (outWord) *outWord = w;
    return sum * wordMult;
}

int Board::scorePerpendicularAt(int r, int c, const Dictionary*, std::string* outWord) const {
    int start = r, end = r;
    while (start-1>=0 && grid[start-1][c] != '.') --start;
    while (end+1<SIZE && grid[end+1][c] != '.') ++end;

    if (start==end) return 0; 

    int wordMult = 1;
    int sum = 0;
    std::string w;
    for (int rr=start; rr<=end; ++rr) {
        char ch = grid[rr][c];
        int lv = letterVal[std::toupper((unsigned char)ch) - 'A'];
        int letterScore = lv;

        if (rr==r) {
            switch (bonus[rr][c]) {
                case DL: letterScore *= 2; break;
                case TL: letterScore *= 3; break;
                case DW: wordMult *= 2;   break;
                case TW: wordMult *= 3;   break;
                default: break;
            }
        }
        sum += letterScore;
        w.push_back(ch);
    }

    if (outWord) *outWord = w;
    return sum * wordMult;
}


void Board::initializeSquareTypes() {
    for (int r=0;r<SIZE;++r) for (int c=0;c<SIZE;++c) bonus[r][c] = N;

    auto set = [&](Bonus b, std::initializer_list<std::pair<int,int>> cells){
        for (auto& rc : cells) bonus[rc.first][rc.second] = b;
    };

    set(TW, {{0,0},{0,7},{0,14},{7,0},{7,14},{14,0},{14,7},{14,14}});

    for (int i=1;i<14;++i) {
        bonus[i][i] = DW;
        bonus[i][14-i] = DW;
    }
    bonus[7][7] = DW;

    set(TL, {
        {1,5},{1,9},{5,1},{5,5},{5,9},{5,13},
        {9,1},{9,5},{9,9},{9,13},{13,5},{13,9}
    });

    set(DL, {
        {0,3},{0,11},{2,6},{2,8},{3,0},{3,7},{3,14},{6,2},{6,6},{6,8},{6,12},
        {7,3},{7,11},
        {8,2},{8,6},{8,8},{8,12},{11,0},{11,7},{11,14},{12,6},{12,8},{14,3},{14,11},
        {2,2},{2,12},{12,2},{12,12}
    });
}

void Board::initLetterValues() {
    int v[26] = {
        /*A*/1,/*B*/3,/*C*/3,/*D*/2,/*E*/1,/*F*/4,/*G*/2,/*H*/4,/*I*/1,/*J*/8,
        /*K*/5,/*L*/1,/*M*/3,/*N*/1,/*O*/1,/*P*/3,/*Q*/10,/*R*/1,/*S*/1,/*T*/1,
        /*U*/1,/*V*/4,/*W*/4,/*X*/8,/*Y*/4,/*Z*/10
    };
    for (int i=0;i<26;++i) letterVal[i]=v[i];
}

bool Board::placeWord(const std::string&, int, int, bool, const Dictionary&) { return false; }
bool Board::isValidPlacement(const std::string&, int, int, bool, const Dictionary&) const { return false; }
std::vector<std::string> Board::getPerpendicularWords(const std::string&, int, int, bool) const { return {}; }
bool Board::checkPerpendicularWords(const std::string&, int, int, bool, const Dictionary&) const { return true; }
int  Board::calculateWordScore(const std::string&) const { return 0; }
int  Board::calculateTotalScore(const std::string&, int, int, bool) const { return 0; }
bool Board::isFirstWord() const { return false; }
bool Board::passesThroughCenter(const std::string&, int, int, bool) const { return true; }
bool Board::isConnectedToExisting(const std::string&, int, int, bool) const { return true; }

std::string Board::getWordAt(int, int, int, int) const { return ""; }
bool Board::hasAdjacentLetter(int, int) const { return false; }
int  Board::calculateLetterScore(char, int, int) const { return 0; }
int  Board::calculateWordScoreWithBonuses(const std::string&, int, int, bool) const { return 0; }
