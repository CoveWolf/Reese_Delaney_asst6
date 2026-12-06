/**
 * @file WordleGame.h
 * @author Reese Delaney
 * @date December, 6 2026
 * @brief Header file for the WordleGame class.
 */

//Includes
#pragma once
#include <string>
#include <vector>

//Enum for the state of a letter in a guess. Absent means the letter is not in the secret word, Present means the letter is in the secret word but in the wrong position, and Correct means the letter is in the correct position.
enum class LetterState { Absent, Present, Correct };

struct GuessResult
{
    std::string Guess;              // uppercase
    std::vector<LetterState> States;
};

//Class representing a Wordle game, which manages the secret word, the player's guesses, and the game state. It provides methods for submitting guesses, checking if the game is over, and retrieving game information such as the secret word, guess history, and win status.
class WordleGame
{
    //Public methods for constructing a game, submitting guesses, and retrieving game information
public:
    static constexpr int DefaultMaxGuesses = 6;

    explicit WordleGame(const std::string& secretWord,
                        int wordLength = 5,
                        int maxGuesses = DefaultMaxGuesses);

    bool SubmitGuess(const std::string& guess);

    int GetWordLength() const { return WordLength; }
    int GetMaxGuesses() const { return MaxGuesses; }
    int GetNumGuesses() const { return static_cast<int>(History.size()); }
    bool HasWon() const { return Won; }
    bool IsOver() const { return Won || GetNumGuesses() >= MaxGuesses; }
    const std::string& GetSecretWord() const { return Secret; }
    const std::vector<GuessResult>& GetHistory() const { return History; }

    //Private member variables for the word length, maximum guesses, secret word, win status, and guess history
private:
    int WordLength = 5;
    int MaxGuesses = DefaultMaxGuesses;
    std::string Secret;
    bool Won = false;
    std::vector<GuessResult> History;
};