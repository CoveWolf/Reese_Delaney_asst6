/**
 * @file Stats.h
 * @author Reese Delaney
 * @date December, 6 2026
 * @brief Header file for the StatsTracker class.
 */

//Includes
#pragma once
#include <string>
#include <vector>

class StatsTracker
{
    //Public methods for loading, saving, recording rounds, and printing summary of stats
public:
    explicit StatsTracker(std::string filePath = "wordle_stats.txt");

    void Load();
    void Save() const;
    void RecordRound(bool won, int guessesUsed, int maxGuesses);
    void PrintSummary() const;

    int GetGamesPlayed() const { return GamesPlayed; }
    int GetGamesWon() const { return GamesWon; }
    int GetCurrentStreak() const { return CurrentStreak; }
    int GetBestStreak() const { return BestStreak; }

    //Prvate member variables for file path and stats
private:
    std::string FilePath;
    int GamesPlayed = 0;
    int GamesWon = 0;
    int CurrentStreak = 0;
    int BestStreak = 0;
    std::vector<int> GuessDistribution; // index = guessesUsed - 1
};