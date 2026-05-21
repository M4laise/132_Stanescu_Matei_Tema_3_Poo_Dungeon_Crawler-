#include "game_manager.h"

#include <iostream>

#include "utils.h"
#include "encounter.h"
#include "player.h"

GameManager::~GameManager()
{
    delete player;
    while (!encounterPath.empty())
    {
        delete encounterPath.front();
        encounterPath.pop();
    }
}

GameManager::GameManager() 
{
    player = new Player(playerStartingHealth, playerMaxEnergy);
    ItemFactory<Weapon> weaponFactory;
    player->addItem(weaponFactory.woodenItem());
    ItemFactory<Shield> shieldFactory;
    player->addItem(shieldFactory.woodenItem());
    currentEncounter = nullptr;
    availableEncounters.assign(3, nullptr);

    bool spawnedBoss = false;
    for (int i = 0; i < encounterAmount; i++)
    {
        encounterType e;
        if (!spawnedBoss && (i == encounterAmount-1 || (i > encounterAmount / 2 && utils::randomRange(0,2) == 0)))
        {
            e = encounterType::Boss;
            spawnedBoss = true;
        }
        else
        {
            int randIdx = utils::randomRange(1,6);

            e = encounterType::Monster;

            if (randIdx == 3)
                e = encounterType::Chest;
            else if (randIdx == 4)
                e = encounterType::Campfire;
        }
        encounterPath.push(encounterFactory(e));
    }

    fillAvailableEncounters();

    // while (!encounterPath.empty())
    // {
    //     std::cout << encounterPath.front()->name << "\n";
    //     encounterPath.pop();
    // }
}

void GameManager::fillAvailableEncounters()
{
    for(int i = 0; i < 3; i++)
    {
        if (availableEncounters[i] == nullptr && !encounterPath.empty())
        {
            availableEncounters[i] = encounterPath.front();
            encounterPath.pop();
        }
    }
}

void GameManager::leaveEncounter()
{
    utils::clearConsole();

    for (Encounter*& it : availableEncounters)
    {
        if (it == currentEncounter)
        {
            it = nullptr;
            break;
        }
    }
    delete currentEncounter;
    currentEncounter=nullptr;
    
    fillAvailableEncounters();
}

void GameManager::displayAvailableEncounters()
{
    for(int i = 0; i < 3; i++)
    {
        if (availableEncounters[i] == nullptr)
        {
            std::cout << "\n";
            continue;
        }
        std::cout << i+1 << ". " << availableEncounters[i]->name << "\n";
    }
}

void GameManager::startEncounter(Encounter* e)
{
    currentEncounter=e;
    e->createEncounter();
}

Encounter* GameManager::encounterFactory(encounterType e) const
{
    switch (e)
    {
        case encounterType::Monster:
            return new MonsterFight();
        case encounterType::Campfire:
            return new Campfire();
        case encounterType::Chest:
            return new Chest();
        case encounterType::Boss:
            return new Boss();
        default:
            return nullptr;
    }
}