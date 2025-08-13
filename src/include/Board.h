#ifndef BOARD_H 
#define BOARD_H

#include <vector>
#include <string>
#include <SDL2/SDL_image.h>

class Dictionary;

class Board {  
public:
    Board(SDL_Renderer* renderer);
    ~Board();

    // Vẽ ảnh board.png 600x600 (0,0)
    void display() const;

    // Snap/toạ độ
    static constexpr int SIZE  = 15;           // 15x15
    static constexpr int BOARD = 600;          // board.png 600x600
    static constexpr int CELL  = BOARD / SIZE; // 40 px

    inline bool pixelToCell(int px, int py, int& outRow, int& outCol) const {
        if (px < 0 || py < 0 || px >= BOARD || py >= BOARD) return false;
        outCol = px / CELL;
        outRow = py / CELL;
        return (outRow >= 0 && outRow < SIZE && outCol >= 0 && outCol < SIZE);
    }

    // Đặt tạm trong lượt hiện tại (khi thả tile)
    bool placeTemp(int row, int col, char letter); // trả false nếu ô đã có chữ
    // Huỷ các đặt tạm (ví dụ khi cancel)
    void revertTemp();
    // Chốt lượt: kiểm tra từ + tính điểm + ghi chữ vào lưới
    // Trả true nếu hợp lệ, scoreOut là tổng điểm; wordsOut liệt kê các từ tạo ra
    bool finalizeMove(const Dictionary& dict, int& scoreOut, std::vector<std::string>& wordsOut);

    // (giữ API cũ để không vỡ build – nếu bạn vẫn gọi)
    bool placeWord(const std::string& word, int x, int y, bool horizontal, const Dictionary& dict);
    bool isValidPlacement(const std::string& word, int x, int y, bool horizontal, const Dictionary& dict) const;
    std::vector<std::string> getPerpendicularWords(const std::string& word, int x, int y, bool horizontal) const;
    bool checkPerpendicularWords(const std::string& word, int x, int y, bool horizontal, const Dictionary& dict) const;
    int calculateWordScore(const std::string& word) const;
    int calculateTotalScore(const std::string& word, int x, int y, bool horizontal) const;
    bool isFirstWord() const;
    bool passesThroughCenter(const std::string& word, int x, int y, bool horizontal) const;
    bool isConnectedToExisting(const std::string& word, int x, int y, bool horizontal) const;

    const std::vector<std::vector<char>>& getGrid() const { return grid; }

private:
    SDL_Renderer* renderer;
    SDL_Texture*  boardTexture;
    std::vector<std::vector<char>> grid;   // chữ đã chốt
    std::vector<std::pair<int,int>> temp;  // các ô đặt tạm của lượt đang chơi

    enum Bonus { N=0, DL=1, TL=2, DW=3, TW=4 };
    Bonus bonus[SIZE][SIZE];                // layout TW/DW/TL/DL
    int   letterVal[26];                    // điểm A..Z

    void initializeSquareTypes();           // hardcode layout chuẩn
    void initLetterValues();                // điểm chữ A..Z

    // Helpers cho tính điểm lượt hiện tại
    bool  contiguousLine(bool horizontal, int fixed, int& start, int& end) const;
    int   scoreWordLine(bool horizontal, int fixed, int start, int end, const Dictionary* dict,
                        std::string* outWord=nullptr) const;
    int   scorePerpendicularAt(int r, int c, const Dictionary* dict, std::string* outWord=nullptr) const;

    // (các khai báo cũ – nếu code cũ của bạn cần, giữ stub trong .cpp)
    std::string getWordAt(int startRow, int startCol, int endRow, int endCol) const;
    bool hasAdjacentLetter(int row, int col) const;
    int  calculateLetterScore(char letter, int row, int col) const;
    int  calculateWordScoreWithBonuses(const std::string& word, int x, int y, bool horizontal) const;
};

#endif
