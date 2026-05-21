#ifndef ENCOUNTER_H
#define ENCOUNTER_H

#include <string>
#include <algorithm>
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
    Combat(std::string type) : Encounter(type) {}
    ~Combat()
    {
        delete enemy;
    }
    
    void startEncounter() override
    {
        player = GameManager::getInstance().player;
        player->resetEnergy();
        player->setBlock(0);
        player->resetWeaponUse();
        enemy->setupAbility();
        updateDisplay();
    }

    bool updateDisplay()
    {
        // update enemy health, display roll, display player action

        utils::clearConsole();

        if (enemy->getHealth() <= 0)
        {
            victory();
            return false;
        }
        
        enemy->displayInfo();
        enemy->declareAbility();
        player->displayItems();
        player->displayInfo();

        std::cout << "Type a number to use the respective item. Type \"next\" to end turn.\n";

        return true;
    }

    virtual void victory() = 0;

    //next
    void nextTurn()
    {
        // enemy deals damage
        // player actions reset

        enemy->performAbiliy();
    
        if (player->getHealth() <= 0)
        {
            utils::clearConsole();
            std::cout <<"You lost!\nType exit to leave the game.\n";
            return;
        }

        enemy->setupAbility();
        player->resetEnergy();
        player->setBlock(0);
        player->resetWeaponUse();

        updateDisplay();
    }

    Enemy* getEnemy() const
    {
        return enemy;
    }
};

class Chest : public Encounter
{
private:
    bool isOpen;
    Player* player;
    public:
    Chest() : Encounter("Chest"), isOpen(false) {}
    
    void startEncounter() override
    {
        player = GameManager::getInstance().player;
        std::cout << "You found a chest!\nType \"open\" to open it!\n";
    }
    
    bool getIsOpen() const
    {
        return isOpen;
    }

    //open
    void openChest()
    {
        if (isOpen)
            return;
        isOpen = true;

        int diceRoll = player->rollDice();
        
        utils::clearConsole();
        std::cout << "You rolled: " << diceRoll << "!\n";
        
        Item* item = getItemFromRoll(diceRoll);

        std::cout << "You got: " << item->getName() <<"!\n";

        player->addItem(item);

        std::cout << "Type \"leave\" to continue your journey.\n";
    }

    Item* getItemFromRoll(int roll)
    {
        Item* item = nullptr;
        int weaponType = utils::randomRange(0, 1);

        int rarity = roll / 5;

        if (weaponType == 0)
        {
            switch (rarity)
            {
                ItemFactory<Weapon> factory;
                case 1: item = factory.woodenItem(); break;
                case 2: item = factory.copperItem(); break;
                case 3: item = factory.silverItem(); break;
                case 4: item = factory.goldItem(); break;
                default : item = factory.woodenItem(); break;
            }
        }
        else
        {
            switch (rarity)
            {
                ItemFactory<Shield> factory;
                case 1: item = factory.woodenItem(); break;
                case 2: item = factory.copperItem(); break;
                case 3: item = factory.silverItem(); break;
                case 4: item = factory.goldItem(); break;
                default : item = factory.woodenItem(); break;
            }
        }

        return item;
    }
};

class MonsterFight : public Combat
{
public:
    enum class difficulty {Easy, Medium, Hard};

private:
    difficulty levelDifficulty;
    bool canLeave;

public:
    MonsterFight() : Combat("Monster") , canLeave(false)
    {
        int randIndex = utils::randomRange(0, 2);
        levelDifficulty = static_cast<difficulty>(randIndex);
        Encounter::name = Encounter::name + " ( " + difficultyToStr(levelDifficulty) + " )";

        EnemyCreator enemyCreator;

        switch (levelDifficulty)
        {
        case difficulty::Easy:
            Combat::enemy = enemyCreator.createEnemy<Goblin>();
            break;
        case difficulty::Medium:
        {
            int rand = utils::randomRange(0, 1);
            if (rand == 0)
                Combat::enemy = enemyCreator.createEnemy<Vampire>();
            else if (rand == 1)
                Combat::enemy = enemyCreator.createEnemy<IceWizard>();
            break;
        }
        case difficulty::Hard:
            Combat::enemy = enemyCreator.createEnemy<Golem>();
            break;
        default:
            Combat::enemy = enemyCreator.createEnemy<Goblin>();
            break;
        }
        
    };

    void victory() override
    {
        std::cout << "You won! \n";

        int chestChance = 1;

        switch(levelDifficulty)
        {
            case difficulty::Easy:
            {
                chestChance = utils::randomRange(1, 10);
                break;
            }
            case difficulty::Medium:
            {
                chestChance = utils::randomRange(1, 4);
                break;
            }
            case difficulty::Hard:
            {
                chestChance = 1;
                break;
            }
            default:
            {
                chestChance = utils::randomRange(1, 10);
            }
        }

        if (chestChance == 1)
        {
            GameManager& gameManager = GameManager::getInstance();
            gameManager.leaveEncounter();
            Chest* rewardChest = new Chest();
            gameManager.startEncounter(rewardChest);
            return;
        }

        std::cout << "Type \"leave\" to continue your journey.\n";
        canLeave = true;
    }

    bool getCanLeave() const
    {
        return canLeave;
    }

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
    bool isUsed;
public:
    Campfire() : Encounter("Campfire"), isUsed(false) {}
    
    void startEncounter() override
    {
        player = GameManager::getInstance().player;
        std::cout << "Player health:" << player->getHealth() << "/" << player->getMaxHealth() << "\n\n";
        std::cout << "You stumbled upon a campfire!\nType \"rest\" to restore some health.\nType \"upgrade\" to increase your luck.\n";
    }

    // heal
    void healPlayer()
    {
        if(isUsed)
            return;
        isUsed = true;

        int missingHealth = player->getMaxHealth() - player->getHealth();
        int healAmount = std::min(missingHealth / 2 + 1, missingHealth);

        utils::clearConsole();
        std::cout << "Your restored " << healAmount << " health.\nType \"leave\" to continue your journey.\n";
    }

    // upgrade
    void increasePlayerDiceLuck()
    {   
        if(isUsed)
            return;
        isUsed = true;

        player->increaseDiceLuck(1);

        utils::clearConsole();
        std::cout << "Your dice throws are now worth +1! Total: " << player->getDiceLuck() << ".\nType \"leave\" to continue your journey.\n";
    }

    bool getIsUsed() const
    {
        return isUsed;
    }
};

class Boss : public Combat
{
public:
    Boss() : Combat("BOSS")
    {
        EnemyCreator enemyCreator;
        Combat::enemy = enemyCreator.createEnemy<Dragon>();
    }

    void victory() override
    {
        std::cout << "Congratulations! You won! \n";
    }
};

#endif