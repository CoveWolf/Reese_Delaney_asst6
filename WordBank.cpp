/**
 * @file WordBank.cpp
 * @author Reese Delaney
 * @date December, 6 2026
 * @brief Implementation file for the WordBank class.
 */

//Include
#include "WordBank.h"
#include "WordleText.h"
#include <algorithm>
#include <fstream>
#include <random>

//Loads the word list from a file, filtering for words of the specified length. The words are stored in uppercase. Returns true if the file was successfully loaded and contains at least one word of the specified length, false otherwise.
bool WordBank::LoadFromFile(const std::string& path, int wordLength)
{
    Words.clear();
    WordLength = wordLength;

    std::ifstream file(path);
    if (!file.is_open())
        return false;

    std::string word;
    while (file >> word)
    {
        if (static_cast<int>(word.size()) == WordLength)
            Words.push_back(ToUpperCopy(word));
    }
    return !Words.empty();
}

//Checks if the specified word is in the word list, ignoring case. The word is converted to uppercase before checking for containment. Returns true if the word is found, false otherwise.
bool WordBank::Contains(const std::string& word) const
{
    return std::find(Words.begin(), Words.end(), ToUpperCopy(word)) != Words.end();
}

//Returns a random word from the word list. If the word list is empty, an empty string is returned. A random number generator is used to select an index in the range of the word list size.
std::string WordBank::RandomWord() const
{
    if (Words.empty())
        return "";

    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<size_t> dist(0, Words.size() - 1);
    return Words[dist(gen)];
}