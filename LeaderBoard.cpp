#include "LeaderBoard.h"
#include <fstream>
#include <iostream>
#include <sstream>

LeaderBoard::LeaderBoard(const std::string& boardFilePath) : filePath(boardFilePath) {
    loadScores();
}

void LeaderBoard::loadScores() {
    std::ifstream inputFile(filePath);
    if (!inputFile.is_open()) {
        return;
    }

    std::string line;
    std::getline(inputFile, line);
    while (std::getline(inputFile, line)) {
        if (line.empty()) {
            continue;
        }
        std::stringstream stream(line);
        std::string detectiveName, result, culpritName, date;
        std::string credibilityText, turnsLeftText;
        std::getline(stream, detectiveName, '|');
        std::getline(stream, result, '|');
        std::getline(stream, credibilityText, '|');
        std::getline(stream, turnsLeftText, '|');
        std::getline(stream, culpritName, '|');
        std::getline(stream, date, '|');

        ScoreRecord record;
        record.detectiveName = detectiveName;
        record.result = result;
        record.credibility = std::stoi(credibilityText);
        record.turnsLeft = std::stoi(turnsLeftText);
        record.culpritName = culpritName;
        record.date = date;
        records.pushBack(record);
    }
}

void LeaderBoard::saveScore(const ScoreRecord& record) {
    std::ofstream outputFile(filePath, std::ios::app);
    if (!outputFile.is_open()) {
        throw std::runtime_error("Could not open leaderboard file.");
    }

    outputFile << record.detectiveName << "|" << record.result << "|"
               << record.credibility << "|" << record.turnsLeft << "|"
               << record.culpritName << "|" << record.date << "\n";
    outputFile.close();
    records.pushBack(record);
}

void LeaderBoard::displayScores() const {
    std::cout << "\n===== Leader Board =====\n";
    if (records.empty()) {
        std::cout << "No scores yet.\n";
        return;
    }

    for (const auto& item : records) {
        std::cout << item.detectiveName << " | " << item.result << " | "
                  << item.credibility << " | " << item.turnsLeft << " | "
                  << item.culpritName << " | " << item.date << "\n";
    }
}

DynamicArray<ScoreRecord> LeaderBoard::getRecords() const {
    return records;
}
