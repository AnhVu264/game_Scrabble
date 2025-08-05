#include "Board.h"
#include "Dictionary.h"
#include <iostream>
#include <iomanip>
#include <cctype>
#include <algorithm>

Board::Board() : grid(SIZE, std::vector<char>(SIZE, '.')), squareTypes(SIZE, std::vector<SquareType>(SIZE, SquareType::NORMAL)) {
    initializeSquareTypes();
}

void Board::initializeSquareTypes() {
    // Triple Word (TW)
    std::vector<std::pair<int, int>> twSquares = {
        {0,0}, {0,7}, {0,14}, {7,0}, {7,14}, {14,0}, {14,7}, {14,14} 
    };
    for (const auto& pos : twSquares) {
        squareTypes[pos.first][pos.second] = SquareType::TW;
    }

    // Double Word (DW)
    std::vector<std::pair<int, int>> dwSquares = {
        {1,1}, {2,2}, {3,3}, {4,4}, {10,10}, {11,11}, {12,12}, {13,13},
        {1,13}, {2,12}, {3,11}, {4,10}, {10,4}, {11,3}, {12,2}, {13,1},
        {7,7}  // ô trung tâm
    };
    for (const auto& pos : dwSquares) {
        squareTypes[pos.first][pos.second] = SquareType::DW;
    }

    // Triple Letter (TL)
    std::vector<std::pair<int, int>> tlSquares = {
        {1,5}, {1,9}, {5,1}, {5,5}, {5,9}, {5,13}, {9,1}, {9,5}, {9,9}, {9,13}, {13,5}, {13,9}
    };
    for (const auto& pos : tlSquares) {
        squareTypes[pos.first][pos.second] = SquareType::TL;
    }

    // Double Letter (DL)
    std::vector<std::pair<int, int>> dlSquares = {
        {0,3}, {0,11}, {2,6}, {2,8}, {3,0}, {3,7}, {3,14}, {6,2}, {6,6}, {6,8}, {6,12},
        {7,3}, {7,11}, {8,2}, {8,6}, {8,8}, {8,12}, {11,0}, {11,7}, {11,14}, {12,6}, {12,8}, {14,3}, {14,11}
    };
    for (const auto& pos : dlSquares) {
        squareTypes[pos.first][pos.second] = SquareType::DL;
    }
}

void Board::display() const {
    // Header với số cột
    std::cout << "     ";
    for (int col = 0; col < SIZE; ++col) {
        std::cout << std::setw(3) << col;
    }
    std::cout << "\n";
    
    // Vẽ đường kẻ trên
    std::cout << "   +";
    for (int col = 0; col < SIZE; ++col) {
        std::cout << "---+";
    }
    std::cout << "\n";
    
    for (int row = 0; row < SIZE; ++row) {
        // Số hàng
        std::cout << std::setw(2) << row << " |";
        
        for (int col = 0; col < SIZE; ++col) {
            if (grid[row][col] != '.') {
                // Hiển thị chữ cái đã đặt
                std::cout << " " << grid[row][col] << " |";
            } else {
                // Hiển thị loại ô đặc biệt
                switch (squareTypes[row][col]) {
                    case SquareType::DL:
                        std::cout << "DL |";
                        break;
                    case SquareType::TL:
                        std::cout << "TL |";
                        break;
                    case SquareType::DW:
                        std::cout << "DW |";
                        break;
                    case SquareType::TW:
                        std::cout << "TW |";
                        break;
                    default:
                        std::cout << "   |";
                        break;
                }
            }
        }
        std::cout << "\n";
        
        // Vẽ đường kẻ giữa các hàng
        if (row < SIZE - 1) {
            std::cout << "   +";
            for (int col = 0; col < SIZE; ++col) {
                std::cout << "---+";
            }
            std::cout << "\n";
        }
    }
    
    // Vẽ đường kẻ dưới
    std::cout << "   +";
    for (int col = 0; col < SIZE; ++col) {
        std::cout << "---+";
    }
    std::cout << "\n";
}

bool Board::isValidPlacement(const std::string& word, int x, int y, bool horizontal, const Dictionary& dict) const {
    // Kiểm tra kích thước bảng
    if (horizontal) {
        if (y + word.size() > SIZE) return false;
        for (size_t i = 0; i < word.size(); ++i) {
            char cell = grid[x][y + i];
            if (cell != '.' && cell != std::toupper(word[i])) return false;
        }
    } else {
        if (x + word.size() > SIZE) return false;
        for (size_t i = 0; i < word.size(); ++i) {
            char cell = grid[x + i][y];
            if (cell != '.' && cell != std::toupper(word[i])) return false;
        }
    }
    
    // Kiểm tra từ đầu tiên phải đi qua ô trung tâm
    if (isFirstWord()) {
        if (!passesThroughCenter(word, x, y, horizontal)) {
            std::cout << "First word must pass through center square (7,7)!\n";
            return false;
        }
    } else {
        // Kiểm tra từ mới phải nối liền với từ đã có
        if (!isConnectedToExisting(word, x, y, horizontal)) {
            std::cout << "Word must be connected to existing words!\n";
            return false;
        }
    }
    
    // Kiểm tra từ vuông góc
    return checkPerpendicularWords(word, x, y, horizontal, dict);
}

bool Board::placeWord(const std::string& word, int x, int y, bool horizontal, const Dictionary& dict) {
    if (!isValidPlacement(word, x, y, horizontal, dict)) return false;
    if (horizontal) {
        for (size_t i = 0; i < word.size(); ++i)
            grid[x][y + i] = std::toupper(word[i]);
    } else {
        for (size_t i = 0; i < word.size(); ++i)
            grid[x + i][y] = std::toupper(word[i]);
    }
    return true;
}

std::vector<std::string> Board::getPerpendicularWords(const std::string& word, int x, int y, bool horizontal) const {
    std::vector<std::string> perpendicularWords;
    
    if (horizontal) {
        // Kiểm tra từ vuông góc (dọc) cho mỗi ký tự của từ ngang
        for (size_t i = 0; i < word.size(); ++i) {
            int row = x;
            int col = y + i;
            
            // Tìm điểm bắt đầu của từ dọc
            int startRow = row;
            while (startRow > 0 && grid[startRow - 1][col] != '.') {
                startRow--;
            }
            
            // Tìm điểm kết thúc của từ dọc
            int endRow = row;
            while (endRow < SIZE - 1 && grid[endRow + 1][col] != '.') {
                endRow++;
            }
            
            // Nếu có từ dọc (dài hơn 1 ký tự)
            if (endRow > startRow) {
                std::string verticalWord = getWordAt(startRow, col, endRow, col);
                if (verticalWord.length() > 1) {
                    perpendicularWords.push_back(verticalWord);
                }
            }
        }
    } else {
        // Kiểm tra từ vuông góc (ngang) cho mỗi ký tự của từ dọc
        for (size_t i = 0; i < word.size(); ++i) {
            int row = x + i;
            int col = y;
            
            // Tìm điểm bắt đầu của từ ngang
            int startCol = col;
            while (startCol > 0 && grid[row][startCol - 1] != '.') {
                startCol--;
            }
            
            // Tìm điểm kết thúc của từ ngang
            int endCol = col;
            while (endCol < SIZE - 1 && grid[row][endCol + 1] != '.') {
                endCol++;
            }
            
            // Nếu có từ ngang (dài hơn 1 ký tự)
            if (endCol > startCol) {
                std::string horizontalWord = getWordAt(row, startCol, row, endCol);
                if (horizontalWord.length() > 1) {
                    perpendicularWords.push_back(horizontalWord);
                }
            }
        }
    }
    
    return perpendicularWords;
}

bool Board::checkPerpendicularWords(const std::string& word, int x, int y, bool horizontal, const Dictionary& dict) const {
    std::vector<std::string> perpendicularWords = getPerpendicularWords(word, x, y, horizontal);
    
    for (const std::string& perpWord : perpendicularWords) {
        if (!dict.isValidWord(perpWord)) {
            std::cout << "Invalid perpendicular word formed: " << perpWord << std::endl;
            return false;
        }
    }
    
    return true;
}

int Board::calculateLetterScore(char letter, int row, int col) const {
    // Điểm số cơ bản cho mỗi chữ cái
    std::vector<int> letterScores = {
        1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10
    };
    
    int baseScore = 0;
    if (letter >= 'A' && letter <= 'Z') {
        baseScore = letterScores[letter - 'A'];
    }
    
    // Áp dụng bonus cho ô đặc biệt
    switch (squareTypes[row][col]) {
        case SquareType::DL:
            return baseScore * 2;
        case SquareType::TL:
            return baseScore * 3;
        default:
            return baseScore;
    }
}

int Board::calculateWordScoreWithBonuses(const std::string& word, int x, int y, bool horizontal) const {
    int letterScore = 0;
    int wordMultiplier = 1;
    
    if (horizontal) {
        for (size_t i = 0; i < word.size(); ++i) {
            int row = x;
            int col = y + i;
            letterScore += calculateLetterScore(word[i], row, col);
            
            // Áp dụng word multiplier
            switch (squareTypes[row][col]) {
                case SquareType::DW:
                    wordMultiplier *= 2;
                    break;
                case SquareType::TW:
                    wordMultiplier *= 3;
                    break;
                default:
                    break;
            }
        }
    } else {
        for (size_t i = 0; i < word.size(); ++i) {
            int row = x + i;
            int col = y;
            letterScore += calculateLetterScore(word[i], row, col);
            
            // Áp dụng word multiplier
            switch (squareTypes[row][col]) {
                case SquareType::DW:
                    wordMultiplier *= 2;
                    break;
                case SquareType::TW:
                    wordMultiplier *= 3;
                    break;
                default:
                    break;
            }
        }
    }
    
    return letterScore * wordMultiplier;
}

int Board::calculateWordScore(const std::string& word) const {
    // Điểm số cho mỗi chữ cái (theo chuẩn Scrabble)
    std::vector<int> letterScores = {
        1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10
    };
    
    int score = 0;
    for (char c : word) {
        if (c >= 'A' && c <= 'Z') {
            score += letterScores[c - 'A'];
        }
    }
    return score;
}

int Board::calculateTotalScore(const std::string& word, int x, int y, bool horizontal) const {
    int totalScore = calculateWordScoreWithBonuses(word, x, y, horizontal);
    
    // Cộng điểm từ các từ vuông góc
    std::vector<std::string> perpendicularWords = getPerpendicularWords(word, x, y, horizontal);
    for (const std::string& perpWord : perpendicularWords) {
        totalScore += calculateWordScore(perpWord);
    }
    
    return totalScore;
}

bool Board::isFirstWord() const {
    for (int row = 0; row < SIZE; ++row) {
        for (int col = 0; col < SIZE; ++col) {
            if (grid[row][col] != '.') {
                return false;
            }
        }
    }
    return true;
}

bool Board::passesThroughCenter(const std::string& word, int x, int y, bool horizontal) const {
    if (horizontal) {
        return (x == CENTER && y <= CENTER && y + word.size() > CENTER);
    } else {
        return (y == CENTER && x <= CENTER && x + word.size() > CENTER);
    }
}

bool Board::isConnectedToExisting(const std::string& word, int x, int y, bool horizontal) const {
    if (isFirstWord()) return true;
    
    bool hasConnection = false;
    
    if (horizontal) {
        for (size_t i = 0; i < word.size(); ++i) {
            int row = x;
            int col = y + i;
            
            // Kiểm tra xem có sử dụng chữ cái đã có không
            if (grid[row][col] != '.') {
                hasConnection = true;
                break;
            }
            
            // Kiểm tra các ô xung quanh
            if (hasAdjacentLetter(row, col)) {
                hasConnection = true;
                break;
            }
        }
    } else {
        for (size_t i = 0; i < word.size(); ++i) {
            int row = x + i;
            int col = y;
            
            // Kiểm tra xem có sử dụng chữ cái đã có không
            if (grid[row][col] != '.') {
                hasConnection = true;
                break;
            }
            
            // Kiểm tra các ô xung quanh
            if (hasAdjacentLetter(row, col)) {
                hasConnection = true;
                break;
            }
        }
    }
    
    return hasConnection;
}

bool Board::hasAdjacentLetter(int row, int col) const {
    // Kiểm tra 4 hướng: trên, dưới, trái, phải
    if (row > 0 && grid[row - 1][col] != '.') return true;
    if (row < SIZE - 1 && grid[row + 1][col] != '.') return true;
    if (col > 0 && grid[row][col - 1] != '.') return true;
    if (col < SIZE - 1 && grid[row][col + 1] != '.') return true;
    
    return false;
}

std::string Board::getWordAt(int startRow, int startCol, int endRow, int endCol) const {
    std::string word;
    
    if (startRow == endRow) {
        // Từ ngang
        for (int col = startCol; col <= endCol; ++col) {
            word += grid[startRow][col];
        }
    } else {
        // Từ dọc
        for (int row = startRow; row <= endRow; ++row) {
            word += grid[row][startCol];
        }
    }
    
    return word;
}

const std::vector<std::vector<char>>& Board::getGrid() const {
    return grid;
} 