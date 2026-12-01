#ifndef GAME_ENGINE_H
#define GAME_ENGINE_H

#include "Character.h"
#include "Cottage.h"
#include "Detective.h"
#include "DynamicArray.h"
#include "LeaderBoard.h"
#include "Scrabble.h"
#include "Suspect.h"
#include "TileRack.h"
#include <memory>
#include <string>

class GameEngine {
private:
    struct ClueWords {
        std::string wordOne;
        std::string wordTwo;
    };

    static GameEngine* instance;

    std::string detectiveName;
    int maxTurns;
    int startingCredibility;
    int wrongTurnPenalty;
    int wrongWordPenalty;
    DynamicArray<std::shared_ptr<Character>> characters;
    DynamicArray<std::shared_ptr<Suspect>> suspects;
    DynamicArray<Location> locationList;
    DynamicArray<ClueWords> clueWords;
    Detective detective;
    Cottage cottage;
    Scrabble scrabble;
    LeaderBoard leaderBoard;
    std::shared_ptr<Suspect> culprit;
    bool gameRunning;
    bool gameWon;

    GameEngine();
    void loadCharactersFromFile();
    void loadLocationsFromFile();
    void loadCluesFromFile();
    void readRulesFromFile();
    void showMainMenu();
    void showGameMenu();
    void chooseNewGame();
    void visitLocation();
    void interviewPerson();
    void formWord();
    void accuseCulprit();
    void showAbout();
    void showRules();
    void showScoreBoard();
    void finishGame();

public:
    static GameEngine& getInstance();
    void start();
    void displayAboutText() const;
    void displayRulesText() const;
};

#endif
