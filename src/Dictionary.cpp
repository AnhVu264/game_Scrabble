#include "Dictionary.h"
#include <fstream>
#include <algorithm>

bool Dictionary::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;
    std::string word;
    while (file >> word) {
        std::transform(word.begin(), word.end(), word.begin(), ::toupper);
        words.insert(word);
    }
    return true;
}

bool Dictionary::isValidWord(const std::string& word) const {
    std::string upperWord = word;
    std::transform(upperWord.begin(), upperWord.end(), upperWord.begin(), ::toupper);
    return words.count(upperWord) > 0;
} 