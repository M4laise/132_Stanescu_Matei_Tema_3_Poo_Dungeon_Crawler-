#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include <queue>

class Player;
class Encounter;

class GameManager
{
public:
    Player* player;
    Encounter* currentEncounter;
    std::vector<Encounter*> availableEncounters;

private:
    enum class encounterType { Monster, Chest, Campfire, Boss };
    const int encounterAmount = 10;
    const int playerStartingHealth = 30;
    const int playerMaxEnergy = 3;
    std::queue<Encounter*> encounterPath;
    
    GameManager();
    
public:
    GameManager(const GameManager&) = delete;
    GameManager& operator=(const GameManager&) = delete;
    ~GameManager();

    static GameManager& getInstance()
    {
        static GameManager instance;
        return instance;
    }

    Encounter* encounterFactory(encounterType e) const;

    void fillAvailableEncounters();

    void startEncounter(Encounter* e);

    void displayAvailableEncounters();

    void leaveEncounter();
};

#endif