#include "Dictionary.h"
#include <fstream>
#include <algorithm>

bool Dictionary::loadFromFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) return false;
    std::string w;
    while (in >> w) {
        std::transform(w.begin(), w.end(), w.begin(), ::toupper);
        words.insert(w);
    }
    return true;
}

bool Dictionary::isValidWord(const std::string& word) const {
    std::string up = word;
    std::transform(up.begin(), up.end(), up.begin(), ::toupper);
    return words.count(up) > 0;
}
