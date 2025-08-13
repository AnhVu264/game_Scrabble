#ifndef DICTIONARY_H
#define DICTIONARY_H

#include <string>
#include <unordered_set>

class Dictionary {
public:
    bool loadFromFile(const std::string& filename); // mỗi dòng 1 từ
    bool isValidWord(const std::string& word) const;

private:
    std::unordered_set<std::string> words;
};

#endif
