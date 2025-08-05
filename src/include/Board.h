#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include <string>

enum class SquareType {
    NORMAL,
    DL,  // Double Letter
    TL,  // Triple Letter
    DW,  // Double Word
    TW   // Triple Word
};

class Board {
public:
    Board();
    void display() const;
    bool placeWord(const std::string& word, int x, int y, bool horizontal, const class Dictionary& dict);
    bool isValidPlacement(const std::string& word, int x, int y, bool horizontal, const class Dictionary& dict) const;
    std::vector<std::string> getPerpendicularWords(const std::string& word, int x, int y, bool horizontal) const;
    bool checkPerpendicularWords(const std::string& word, int x, int y, bool horizontal, const class Dictionary& dict) const;
    int calculateWordScore(const std::string& word) const;
    int calculateTotalScore(const std::string& word, int x, int y, bool horizontal) const;
    bool isFirstWord() const;
    bool passesThroughCenter(const std::string& word, int x, int y, bool horizontal) const;
    bool isConnectedToExisting(const std::string& word, int x, int y, bool horizontal) const;
    const std::vector<std::vector<char>>& getGrid() const;
private:
    static const int SIZE = 15;
    static const int CENTER = 7;
    std::vector<std::vector<char>> grid;
    std::vector<std::vector<SquareType>> squareTypes;
    void initializeSquareTypes();
    std::string getWordAt(int startRow, int startCol, int endRow, int endCol) const;
    bool hasAdjacentLetter(int row, int col) const;
    int calculateLetterScore(char letter, int row, int col) const;
    int calculateWordScoreWithBonuses(const std::string& word, int x, int y, bool horizontal) const;
};

#endif 