/**
 * @file WordBank.h
 * @author Reese Delaney
 * @date December, 6 2026
 * @brief Header file for the WordBank class.
 */

//Includes
#pragma once
#include <string>
#include <vector>

class WordBank
{
    //Public methods for loading a word list from a file, checking if a word is in the list, and getting a random word from the list
public:
    bool LoadFromFile(const std::string& path, int wordLength = 5);
    bool Contains(const std::string& word) const;
    std::string RandomWord() const;

    size_t Size() const { return Words.size(); }
    int GetWordLength() const { return WordLength; }

    //Private member variables for the word length and the list of words
private:
    int WordLength = 5;
    std::vector<std::string> Words;   // stored uppercase
};