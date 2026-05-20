#ifndef ENCOUNTER_H
#define ENCOUNTER_H

#include <string>
#include <iostream>

#include "utils.h"
#include "enemy.h"
#include "player.h"
#include "game_manager.h"

class Encounter
{
private:
protected:
    explicit Encounter(std::string name) : name(name) {};
    virtual void startEncounter() = 0;

public:
    std::string name;
    virtual ~Encounter() {}

    void createEncounter()
    {
        utils::clearConsole();

        startEncounter();
    }
    
};

class Combat : public Encounter
{
private:
    Player* player;
protected:
    Enemy* enemy;
public:
    Combat(std::string type) : Encounter(type) 
    {
        enemy = new Enemy(25, "Goblin");
    }
    
    void startEncounter() override
    {
        player = GameManager::getInstance().player;
        updateDisplay();
    }

    void updateDisplay()
    {
        // update enemy health, display roll, display player action

        utils::clearConsole();
        enemy->displayInfo();
        player->displayItems();
        player->displayInfo();

        std::cout << "Type a number to use the respective item. Type \"next\" to end turn.\n";
    }

    //next
    void nextTurn()
    {
        // enemy deals damage
        // player actions reset
    }

    Enemy* getEnemy() const
    {
        return enemy;
    }
};

class MonsterFight : public Combat
{
public:
    enum class difficulty {Easy, Medium, Hard};

private:
    difficulty levelDifficulty;

public:
    MonsterFight() : Combat("Monster") 
    {
        int randIndex = utils::randomRange(0, 2);
        levelDifficulty = static_cast<difficulty>(randIndex);
        Encounter::name = Encounter::name + " ( " + difficultyToStr(levelDifficulty) + " )";
    };

    std::string difficultyToStr(difficulty d) const
    {
        switch (d)
        {
            case difficulty::Easy:
                return "Easy";
            case difficulty::Medium:
                return "Medium";
            case difficulty::Hard:
                return "Hard";
            default:
                return "Default";
        }
    }

};

class Campfire: public Encounter
{
private:
    Player* player;
public:
    Campfire() : Encounter("Campfire") 
    {
    }
    
    void startEncounter() override
    {
        player = GameManager::getInstance().player;
        std::cout << "You stumbled upon a campfire!\nType \"rest\" to restore some health.\nType \"upgrade\" to increase your luck.\n";
    }

    // heal
    void healPlayer()
    {
        int missingHealth = player->getMaxHealth() - player->getHealth();
        int healAmount = missingHealth / 2 + 1;

        std::cout << "Your restored " << healAmount << " health.\nType \"leave\" to continue your journey.\n";
    }

    // upgrade
    void increasePlayerDiceLuck()
    {
        player->increaseDiceLuck(1);

        std::cout << "Your dice throws are now worth +1! Total: " << player->getDiceLuck() << ".\nType \"leave\" to continue your journey.\n";
    }
};

class Chest : public Encounter
{
private:
    Player* player;
public:
    Chest() : Encounter("Chest") {}

    void startEncounter() override
    {
        player = GameManager::getInstance().player;
        std::cout << "You found a chest!\nType \"open\" to open it!\n";
    }

    //open
    void openChest()
    {

    }
};

class Boss : public Combat
{
public:
    Boss() : Combat("BOSS") {}
};

#endif