/**
 * @file main.cpp
 * @author Reese Delaney
 * @date December, 6 2026
 * @brief Implementation file for the main function for Wordle.
 */

//includes
#include <iostream>
#include <limits>
#include <string>
#include "Stats.h"
#include "WordleGame.h"
#include "WordBank.h"

//This function takes a GuessResult and shows the user which letters are 
//correct, present, or absent. Correct letters are shown as themselves, present letters are shown with an asterisk before them, and absent letters are shown as a dash.
static std::string RenderFeedback(const GuessResult& r, int wordLength)
{
    std::string out;
    for (int i = 0; i < wordLength; ++i)
    {
        switch (r.States[i])
        {
        case LetterState::Correct: out += r.Guess[i];             break;
        case LetterState::Present: out += '*'; out += r.Guess[i]; break;
        default:                   out += '-';                    break;
        }
    }
    return out;
}

//This function holds keeps track of user guesses and displays previois guesses to the user. It also shows how many guesses the user has left.
static void PrintHistory(const WordleGame& game)
{
    const int len = game.GetWordLength();
    std::cout << "\n";
    int n = 1;
    for (const GuessResult& r : game.GetHistory())
        std::cout << n++ << ". " << r.Guess << "   " << RenderFeedback(r, len) << "\n";

    const int remaining = game.GetMaxGuesses() - game.GetNumGuesses();
    if (!game.HasWon() && remaining > 0)
        std::cout << "Guesses remaining: " << remaining << "\n";
    std::cout << "\n";
}




static int PromptIntInRange(const std::string& prompt, int minVal, int maxVal)
{
    while (true)
    {
        std::cout << prompt;

        int value = 0;
        if (std::cin >> value)
        {
            if (value >= minVal && value <= maxVal)
                return value;

            std::cout << "Invalid choice. Please enter a number from "
                      << minVal << " to " << maxVal << ".\n";
        }
        else
        {
            if (std::cin.eof())
                return -1;

            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Please enter a valid number.\n";
        }
    }
}


//Called at start of game to prompt user for word length and max guesses. 

//Prints options for word length to guess on
static int PromptWordLength()
{
    return PromptIntInRange(
        "\nChoose a word length (5-11):\n"
        "  5  - 5-letter word\n"
        "  6  - 6-letter word\n"
        "  7  - 7-letter word\n"
        "  8  - 8-letter word\n"
        "  9  - 9-letter word\n"
        "  10 - 10-letter word\n"
        "  11 - 11-letter word\n"
        "> ",
        5,
        11
    );
}

//Prints options for max # of guesses to guess the word in
static int PromptMaxGuesses()
{
    return PromptIntInRange(
        "\nHow many guesses would you like? (1-12, default 6): ",
        1,
        12
    );
}

//Main function
int main()
{
    //Prints welcome message and player stats
    std::cout << "Welcome to Wordle!\n";

    //Calls stats from the stats file and prints them to the user
    StatsTracker stats("wordle_stats.txt");
    stats.Load();
    stats.PrintSummary();

    //Main game loop

    //Play again is used to determine if game is active, if so, the loop is active
    char playAgain = 'y';

    while (playAgain == 'y' || playAgain == 'Y')
    {
        //Prompt user for word length and max guesses, and load the corresponding word list from by creating a WordBank instance. 
        //If the word list cannot be loaded, the user is prompted to try again or exit the game.
        int length = PromptWordLength();
        if (length < 0)
            return 0;

        const std::string wordFile = std::to_string(length) + "-Letter-Words.txt";

        //Create a WordBank instance and load the corresponding word list from the file
        WordBank bank;
        if (!bank.LoadFromFile(wordFile, length))
        {
            std::cout << "Could not load " << wordFile << "\n";
            std::cout << "Try another length? (y/n): ";
            if (!(std::cin >> playAgain))
                return 0;
            continue;
        }
        
        //Prompt user for max guesses and generate an approriate Word to guess via teh WordleGame instance
        int maxGuesses = PromptMaxGuesses();
        if (maxGuesses < 0)
            return 0;

        WordleGame game(bank.RandomWord(), length, maxGuesses);
        std::string guess;

        //Initial prompt to user to enter guesses, and loop until the game is over. If the user enters an invalid guess, they are prompted to try again.
        std::cout << "Enter " << length << "-letter guesses (" << maxGuesses << " tries):\n";

        //Loop until the game is over, prompting the user for guesses and displaying the history of guesses and feedback after each guess.
        while (!game.IsOver())
        {
            //Prompt user for a guess
            if (!(std::cin >> guess))
                return 0;

            //Check if the guess is valid, if not, prompt the user to try again
            if (static_cast<int>(guess.size()) != length)
            {
                std::cout << "Please enter exactly " << length << " letters.\n";
                continue;
            }

            //Check if the guess is in the word list, if not, prompt the user to try again
            if (!bank.Contains(guess))
            {
                std::cout << "Not in word list. Try again.\n";
                continue;
            }

            //Submit the guess to the game and print the history of guesses and feedback
            game.SubmitGuess(guess);
            PrintHistory(game);
        }

        //If user has won, print a congratulatory message, and if the user has lost, print the correct word. Record the round in the stats and print the updated stats to the user.

        if (game.HasWon())
            std::cout << "You got it!\n";
        //If user has lost, print the correct word
        else
            std::cout << "Out of guesses! The word was " << game.GetSecretWord() << ".\n";

        //Record the round in the stats and print the updated stats to the user
        stats.RecordRound(game.HasWon(), game.GetNumGuesses(), game.GetMaxGuesses());
        stats.PrintSummary();

        //Prompt user to play again, if not, exit the game 
        std::cout << "Play again? (y/n): ";
        if (!(std::cin >> playAgain))
            return 0;
    }

    return 0;
}