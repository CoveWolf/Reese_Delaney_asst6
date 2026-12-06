/**
 * @file WordleGame.cpp
 * @author Reese Delaney
 * @date December, 6 2026
 * @brief Implementation file for the WordleGame class.
 */

//Includes
#include "WordleGame.h"
#include "WordleText.h"

//Constructs a WordleGame instance with the specified secret word, word length, and maximum number of guesses. The secret word is converted to uppercase and stored. If the word length or maximum guesses are not positive, they default to the length of the secret word and DefaultMaxGuesses, respectively.
WordleGame::WordleGame(const std::string& secretWord, int wordLength, int maxGuesses)
    : WordLength(wordLength > 0 ? wordLength : static_cast<int>(secretWord.size()))
    , MaxGuesses(maxGuesses > 0 ? maxGuesses : DefaultMaxGuesses)
    , Secret(ToUpperCopy(secretWord))
{
}

//Submits a guess to the game, checking it against the secret word. The guess is converted to uppercase and compared to the secret word. The function returns false if the game is over, the guess length does not match the word length, or the secret word length does not match the word length. Otherwise, it evaluates the guess and updates the game state accordingly, returning true.
bool WordleGame::SubmitGuess(const std::string& guess)
{
    if (IsOver() ||
        static_cast<int>(guess.size()) != WordLength ||
        static_cast<int>(Secret.size()) != WordLength)
        return false;

    GuessResult result;
    result.Guess = ToUpperCopy(guess);
    result.States.assign(WordLength, LetterState::Absent);

    std::vector<bool> used(WordLength, false);
    int correct = 0;

    // PASS 1: exact matches first
    for (int i = 0; i < WordLength; ++i)
    {
        if (result.Guess[i] == Secret[i])
        {
            result.States[i] = LetterState::Correct;
            used[i] = true;
            ++correct;
        }
    }

    for (int i = 0; i < WordLength; ++i)
    {
        if (result.States[i] == LetterState::Correct)
            continue;

        for (int j = 0; j < WordLength; ++j)
        {
            if (!used[j] && result.Guess[i] == Secret[j])
            {
                result.States[i] = LetterState::Present;
                used[j] = true;
                break;
            }
        }
    }

    History.push_back(result);
    if (correct == WordLength)
        Won = true;

    return true;
}