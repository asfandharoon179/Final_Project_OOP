#include "GameEngine.h"
#include "GameException.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

GameEngine* GameEngine::instance = nullptr;

static DynamicArray<std::string> splitText(const std::string& text, char delimiter) {
    DynamicArray<std::string> parts;
    std::stringstream stream(text);
    std::string item;
    while (std::getline(stream, item, delimiter)) {
        parts.pushBack(item);
    }
    return parts;
}

static int getProfileColumn(const std::string& role) {
    if (role == "Cook") return 4;
    if (role == "Guard") return 5;
    if (role == "Servant") return 6;
    if (role == "Partner_1") return 7;
    if (role == "Partner_2") return 8;
    if (role == "PA") return 9;
    if (role == "Child") return 10;
    return -1;
}

static int getLocationProfileColumn(const std::string& role) {
    if (role == "Cook") return 2;
    if (role == "Guard") return 3;
    if (role == "Servant") return 4;
    if (role == "Partner_1") return 5;
    if (role == "Partner_2") return 6;
    if (role == "PA") return 7;
    if (role == "Child") return 8;
    return -1;
}

GameEngine::GameEngine()
    : detectiveName("Agent_007"), maxTurns(25), startingCredibility(100), wrongTurnPenalty(5), wrongWordPenalty(10),
      detective("Agent_007"), leaderBoard("data/leaderBoard.txt"), culprit(nullptr), gameRunning(false), gameWon(false) {
    readRulesFromFile();
    loadCharactersFromFile();
    loadLocationsFromFile();
    loadCluesFromFile();
}

GameEngine& GameEngine::getInstance() {
    if (instance == nullptr) {
        instance = new GameEngine();
    }
    return *instance;
}

void GameEngine::readRulesFromFile() {
    std::ifstream file("data/rules.txt");
    if (!file.is_open()) {
        maxTurns = 25;
        startingCredibility = 100;
        wrongTurnPenalty = 5;
        wrongWordPenalty = 10;
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        auto parts = splitText(line, '=');
        if (parts.size() != 2) continue;
        std::string key = parts[0];
        std::string value = parts[1];

        if (key == "Max_Turns") maxTurns = std::stoi(value);
        else if (key == "Starting_Credibility") startingCredibility = std::stoi(value);
        else if (key == "Every_Wrong_Turn") wrongTurnPenalty = std::abs(std::stoi(value));
        else if (key == "Every_Wrong_Word") wrongWordPenalty = std::abs(std::stoi(value));
    }

    detective.setCredibility(startingCredibility);
    detective.setTurnsUsed(0);
}

void GameEngine::loadCharactersFromFile() {
    std::ifstream file("data/characters.txt");
    if (!file.is_open()) {
        return;
    }

    std::string line;
    std::getline(file, line);
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        auto parts = splitText(line, '|');
        if (parts.size() < 12) continue;

        std::string name = parts[0];
        std::string role = parts[1];
        std::string nationality = parts[2];
        std::shared_ptr<Suspect> suspect = nullptr;
        if (role == "Victim") {
            auto victim = std::make_shared<Victim>(name, nationality);
            characters.pushBack(victim);
        } else if (role == "Cook") {
            suspect = std::make_shared<Cook>(name, nationality, false);
        } else if (role == "Guard") {
            suspect = std::make_shared<Guard>(name, nationality, false);
        } else if (role == "Servant") {
            suspect = std::make_shared<Servant>(name, nationality, false);
        } else if (role == "Partner_1") {
            suspect = std::make_shared<PartnerOne>(name, nationality, false);
        } else if (role == "Partner_2") {
            suspect = std::make_shared<PartnerTwo>(name, nationality, false);
        } else if (role == "PA") {
            suspect = std::make_shared<PersonalAssistant>(name, nationality, false);
        } else if (role == "Child") {
            suspect = std::make_shared<OwnerChild>(name, nationality, false);
        }

        if (suspect != nullptr) {
            suspect->setRole(role);
            characters.pushBack(suspect);
            suspects.pushBack(suspect);
        }
    }
}

void GameEngine::loadLocationsFromFile() {
    std::ifstream file("data/locations.txt");
    if (!file.is_open()) {
        return;
    }

    std::string line;
    std::getline(file, line);
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        auto parts = splitText(line, '|');
        if (parts.size() < 9) continue;

        Location place(parts[0], std::stoi(parts[1]), parts[2][0]);
        locationList.pushBack(place);
        cottage.addLocation(place);
    }
}

void GameEngine::loadCluesFromFile() {
    std::ifstream file("data/clue.txt");
    if (!file.is_open()) {
        return;
    }

    std::string line;
    std::getline(file, line);
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        auto parts = splitText(line, '|');
        if (parts.size() < 3) continue;
        clueWords.pushBack({parts[1], parts[2]});
    }
}

void GameEngine::showMainMenu() {
    std::cout << "\n+=============================================+\n";
    std::cout << "|       THE LOCKER HEIST - MAIN MENU        |\n";
    std::cout << "+=============================================+\n";
    std::cout << "  [1] New Game\n";
    std::cout << "  [2] View Leader/Score Board\n";
    std::cout << "  [3] About\n";
    std::cout << "  [4] Rules\n";
    std::cout << "  [5] Exit\n";
    std::cout << "+=============================================+\n";
}

void GameEngine::showGameMenu() {
    std::cout << "\n==== Game Menu ====\n";
    std::cout << "[1] Visit a Location\n";
    std::cout << "[2] Interview a Person\n";
    std::cout << "[3] View Scrabble Board\n";
    std::cout << "[4] Form a Word\n";
    std::cout << "[5] Accuse a Suspect\n";
    std::cout << "[6] Quit\n";
}

void GameEngine::displayAboutText() const {
    std::ifstream file("data/about.txt");
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            std::cout << line << "\n";
        }
    } else {
        std::cout << "The information file is missing.\n";
    }
}

void GameEngine::displayRulesText() const {
    std::ifstream file("data/rules.txt");
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            std::cout << line << "\n";
        }
    } else {
        std::cout << "No rule file found.\n";
    }
}

void GameEngine::chooseNewGame() {
    std::cout << "Enter detective name: ";
    std::cin >> detectiveName;
    detective = Detective(detectiveName);
    detective.setCredibility(startingCredibility);
    detective.setTurnsUsed(0);
    cottage.resetSearchedLocations();
    scrabble.resetBoard();

    if (suspects.empty()) {
        throw InvalidWordException();
    }

    for (auto& suspect : suspects) {
        suspect->setIsCulprit(false);
        suspect->setInterviewed(false);
    }

    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    int randomIndex = std::rand() % suspects.size();
    culprit = suspects[randomIndex];
    culprit->setIsCulprit(true);

    std::string culpritRole = culprit->getRole();
    int profileColumn = getProfileColumn(culpritRole);
    int locationColumn = getLocationProfileColumn(culpritRole);

    std::ifstream characterFile("data/characters.txt");
    if (characterFile.is_open()) {
        std::string header;
        std::getline(characterFile, header);
        std::string line;
        while (std::getline(characterFile, line)) {
            if (line.empty()) continue;
            auto parts = splitText(line, '|');
            if (parts.size() < 12 || profileColumn < 0) continue;

            for (auto& suspect : suspects) {
                if (suspect->getName() == parts[0]) {
                    suspect->setClue(parts[profileColumn][0], std::stoi(parts[3]), "", "");
                    break;
                }
            }
        }
    }

    if (locationColumn >= 0) {
        std::ifstream locationFile("data/locations.txt");
        if (locationFile.is_open()) {
            std::string header;
            std::getline(locationFile, header);
            std::string line;
            int locationIndex = 0;
            while (std::getline(locationFile, line) && locationIndex < cottage.getLocationCount()) {
                if (line.empty()) continue;
                auto parts = splitText(line, '|');
                if (locationColumn < 0 || static_cast<size_t>(locationColumn) >= parts.size()) continue;
                cottage.setLocationDetails(locationIndex, std::stoi(parts[1]), parts[locationColumn][0]);
                locationIndex++;
            }
        }
    }

    std::ifstream clueFile("data/clue.txt");
    if (clueFile.is_open()) {
        std::string header;
        std::getline(clueFile, header);
        std::string line;
        while (std::getline(clueFile, line)) {
            if (line.empty()) continue;
            auto parts = splitText(line, '|');
            if (parts.size() >= 3 && parts[0] == culpritRole) {
                culprit->setClue(culprit->getClueLetter(), culprit->getCluePosition(),
                                 parts[1], parts[2]);
                break;
            }
        }
    }

    std::cout << "A culprit has been chosen. The detective game has started!\n";
    std::cout << "Credibility: " << detective.getCredibility() << " | Turns used: " << detective.getTurnsUsed() << "\n";
    std::cout << "Tile Rack: " << detective.getRack().displayRack() << "\n";
    scrabble.showBoard();
    gameRunning = true;
    gameWon = false;
}

void GameEngine::visitLocation() {
    cottage.showLocations();
    int choice;
    std::cout << "Pick a location number: ";
    std::cin >> choice;
    choice--;

    if (choice < 0 || choice >= cottage.getLocationCount()) {
        throw InvalidPositionException();
    }

    const Location& place = cottage.getLocationAt(choice);
    if (!place.searched) {
        cottage.searchLocation(choice);
        detective.addLetterToRack(place.letter);
        scrabble.placeLetter(1, place.boardPosition, place.letter);
        std::cout << "You found the letter '" << place.letter << "' at position " << place.boardPosition << " in Word 1.\n";
        scrabble.showBoard();
    } else {
        std::cout << "This location has already been searched.\n";
    }
}

void GameEngine::interviewPerson() {
    std::cout << "\n==== Character Menu ====\n";
    int index = 1;
    for (const auto& suspect : suspects) {
        std::cout << "[" << index++ << "] " << suspect->getName() << " (" << suspect->getRole() << ")";
        if (suspect->isInterviewed()) {
            std::cout << " - Interviewed\n";
        } else {
            std::cout << " - Not Interviewed\n";
        }
    }
    std::cout << "======================\n";

    int choice;
    std::cout << "Pick a suspect number: ";
    std::cin >> choice;
    choice--;

    if (choice < 0 || choice >= static_cast<int>(suspects.size())) {
        throw InvalidPositionException();
    }

    auto person = suspects[choice];
    if (!person->isInterviewed()) {
        person->setInterviewed(true);
        detective.addLetterToRack(person->getClueLetter());
        scrabble.placeLetter(2, person->getCluePosition(), person->getClueLetter());
        std::cout << "You interviewed " << person->getName() << " and gained the letter '" << person->getClueLetter() << "'.\n";
        scrabble.showBoard();
    } else {
        std::cout << "This person was already interviewed.\n";
    }
}

void GameEngine::formWord() {
    std::string wordOneGuess;
    std::string wordTwoGuess;
    std::cout << "Enter your guess for Word 1: ";
    std::cin >> wordOneGuess;
    std::cout << "Enter your guess for Word 2: ";
    std::cin >> wordTwoGuess;

    std::transform(wordOneGuess.begin(), wordOneGuess.end(), wordOneGuess.begin(), ::toupper);
    std::transform(wordTwoGuess.begin(), wordTwoGuess.end(), wordTwoGuess.begin(), ::toupper);

    if (culprit == nullptr) {
        throw InvalidWordException();
    }

    std::string hiddenWordOne = culprit->getWordOne();
    std::string hiddenWordTwo = culprit->getWordTwo();

    if (wordOneGuess == hiddenWordOne && wordTwoGuess == hiddenWordTwo) {
        std::cout << "Correct! This means the culprit is likely " << culprit->getName() << ".\n";
        gameWon = true;
    } else {
        detective.setCredibility(detective.getCredibility() - wrongWordPenalty);
        std::cout << "Wrong word. Your credibility is now " << detective.getCredibility() << "\n";
    }
}

void GameEngine::accuseCulprit() {
    std::string accusation;
    std::cout << "Type the suspect name to accuse: ";
    std::cin >> accusation;

    if (culprit != nullptr && accusation == culprit->getName()) {
        std::cout << "Correct accusation! You solved the case.\n";
        gameWon = true;
    } else {
        detective.setCredibility(detective.getCredibility() - wrongTurnPenalty);
        std::cout << "Wrong accusation. Your credibility is now " << detective.getCredibility() << "\n";
    }
}

void GameEngine::showAbout() {
    displayAboutText();
}

void GameEngine::showRules() {
    displayRulesText();
}

void GameEngine::showScoreBoard() {
    leaderBoard.displayScores();
}

void GameEngine::finishGame() {
    ScoreRecord record;
    record.detectiveName = detective.getName();
    record.result = gameWon ? "WIN" : "LOSE";
    record.credibility = detective.getCredibility();
    record.turnsLeft = maxTurns - detective.getTurnsUsed();
    record.culpritName = culprit != nullptr ? culprit->getName() : "Unknown";
    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);
    char dateBuffer[16] = {};
    if (localTime != nullptr) {
        std::strftime(dateBuffer, sizeof(dateBuffer), "%d-%m-%y", localTime);
    }
    record.date = dateBuffer[0] != '\0' ? dateBuffer : "Unknown";
    leaderBoard.saveScore(record);

    std::cout << "\n=== Final Result ===\n";
    std::cout << "Detective: " << record.detectiveName << "\n";
    std::cout << "Result: " << record.result << "\n";
    std::cout << "Credibility: " << record.credibility << "\n";
    std::cout << "Turns left: " << record.turnsLeft << "\n";
    std::cout << "Culprit: " << record.culpritName << "\n";
    std::cout << "===================\n";
    gameRunning = false;
}

void GameEngine::start() {
    int choice = 0;
    while (choice != 5) {
        showMainMenu();
        std::cout << "Choice: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Please enter a number.\n";
            continue;
        }

        try {
            switch (choice) {
                case 1:
                    chooseNewGame();
                    while (gameRunning) {
                        showGameMenu();
                        std::cout << "Choice: ";
                        int gameChoice;
                        if (!(std::cin >> gameChoice)) {
                            std::cin.clear();
                            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                            std::cout << "Please enter a number.\n";
                            continue;
                        }

                        switch (gameChoice) {
                            case 1:
                                visitLocation();
                                detective.increaseTurn();
                                break;
                            case 2:
                                interviewPerson();
                                detective.increaseTurn();
                                break;
                            case 3:
                                scrabble.showBoard();
                                break;
                            case 4:
                                formWord();
                                detective.increaseTurn();
                                break;
                            case 5:
                                accuseCulprit();
                                detective.increaseTurn();
                                break;
                            case 6:
                                finishGame();
                                gameRunning = false;
                                break;
                            default:
                                std::cout << "Please pick a valid menu option.\n";
                        }

                        if (gameWon || detective.getCredibility() <= 0 || detective.getTurnsUsed() >= maxTurns) {
                            finishGame();
                            gameRunning = false;
                            break;
                        }
                    }
                    break;
                case 2:
                    showScoreBoard();
                    break;
                case 3:
                    showAbout();
                    break;
                case 4:
                    showRules();
                    break;
                case 5:
                    std::cout << "Goodbye, Detective.\n";
                    break;
                default:
                    std::cout << "Please choose a valid option from the menu.\n";
            }
        } catch (const std::exception& error) {
            std::cout << "Exception: " << error.what() << "\n";
        }
    }
}
