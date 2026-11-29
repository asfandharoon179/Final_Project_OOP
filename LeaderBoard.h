#ifndef LEADER_BOARD_H
#define LEADER_BOARD_H

#include "DynamicArray.h"
#include <string>

struct ScoreRecord {
    std::string detectiveName;
    std::string result;
    int credibility;
    int turnsLeft;
    std::string culpritName;
    std::string date;
};

class LeaderBoard {
private:
    DynamicArray<ScoreRecord> records;
    std::string filePath;

public:
    LeaderBoard(const std::string& boardFilePath = "data/leaderBoard.txt");
    void loadScores();
    void saveScore(const ScoreRecord& record);
    void displayScores() const;
    DynamicArray<ScoreRecord> getRecords() const;
};

#endif
