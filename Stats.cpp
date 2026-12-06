/**
 * @file Stats.cpp
 * @author Reese Delaney
 * @date December, 6 2026
 * @brief Implementation file for the StatsTracker class.
 */

//includes
#include "Stats.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

//Stores the path to the stats file (stats default to zero via member initializers).
StatsTracker::StatsTracker(std::string filePath)
    : FilePath(std::move(filePath))
{
}

//Loads the stats from the stats file, if it exists. If it does not exist, the stats are initialized to zero.
void StatsTracker::Load()
{
    GamesPlayed = 0;
    GamesWon = 0;
    CurrentStreak = 0;
    BestStreak = 0;
    GuessDistribution.clear();

    //Open the stats file for reading.
    std::ifstream in(FilePath);
    if (!in.is_open())
        return; // First run: no stats file yet

    //Read the stats from the file, line by line, and parse the key-value pairs. If a key is not recognized, it is ignored. If a value is not a valid integer, it is ignored.
    std::string line;
    while (std::getline(in, line))
    {
        std::istringstream iss(line);
        std::string key;
        if (!(iss >> key))
            continue;

        if (key == "PLAYED")
            iss >> GamesPlayed;
        else if (key == "WON")
            iss >> GamesWon;
        else if (key == "STREAK")
            iss >> CurrentStreak;
        else if (key == "BEST_STREAK")
            iss >> BestStreak;
        else if (key == "DIST")
        {
            GuessDistribution.clear();
            int count = 0;
            while (iss >> count)
                GuessDistribution.push_back(std::max(0, count));
        }
    }
}

//Saves the stats to the stats file, overwriting any existing file. If the file cannot be opened for writing, the function returns without saving.
void StatsTracker::Save() const
{
    std::ofstream out(FilePath, std::ios::trunc);
    if (!out.is_open())
        return;

    out << "PLAYED " << GamesPlayed << "\n";
    out << "WON " << GamesWon << "\n";
    out << "STREAK " << CurrentStreak << "\n";
    out << "BEST_STREAK " << BestStreak << "\n";
    out << "DIST";
    for (int count : GuessDistribution)
        out << " " << count;
    out << "\n";
}

//Records the result of a round, updating the stats accordingly. If the player won, the current streak is incremented and the best streak is updated if necessary. The guess distribution is updated based on the number of guesses used. If the player lost, the current streak is reset to zero. After updating the stats, they are saved to the stats file.
void StatsTracker::RecordRound(bool won, int guessesUsed, int maxGuesses)
{
    ++GamesPlayed;

    if (won)
    {
        ++GamesWon;
        ++CurrentStreak;
        if (CurrentStreak > BestStreak)
            BestStreak = CurrentStreak;

        if (guessesUsed > 0)
        {
            const int bucketIndex = guessesUsed - 1;
            const int targetSize = std::max(maxGuesses, bucketIndex + 1);
            if (static_cast<int>(GuessDistribution.size()) < targetSize)
                GuessDistribution.resize(targetSize, 0);
            ++GuessDistribution[bucketIndex];
        }
    }
    else
    {
        CurrentStreak = 0;
    }

    Save();
}

//Prints a summary of the player's stats to the console, including the number of games played, won, win rate, current streak, best streak, and guess distribution. The win rate is calculated as the percentage of games won out of games played, formatted to one decimal place. The guess distribution shows how many times the player guessed the word in 1, 2, ..., maxGuesses attempts.
void StatsTracker::PrintSummary() const
{
    const double winRate = (GamesPlayed > 0)
        ? (100.0 * static_cast<double>(GamesWon) / static_cast<double>(GamesPlayed))
        : 0.0;

    std::cout << "\n=== Player Stats ===\n";
    std::cout << "Played:         " << GamesPlayed << "\n";
    std::cout << "Won:            " << GamesWon << "\n";
    std::cout << "Win Rate:       " << std::fixed << std::setprecision(1) << winRate << "%\n";
    std::cout << "Current Streak: " << CurrentStreak << "\n";
    std::cout << "Best Streak:    " << BestStreak << "\n";

    if (!GuessDistribution.empty())
    {
        std::cout << "Guess Distribution:\n";
        for (size_t i = 0; i < GuessDistribution.size(); ++i)
            std::cout << "  " << (i + 1) << " guess" << (i == 0 ? "" : "es")
                      << ": " << GuessDistribution[i] << "\n";
    }
    std::cout << "====================\n\n";
}