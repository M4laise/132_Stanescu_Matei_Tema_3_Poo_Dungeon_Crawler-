#include <vector>
#include <iostream>
#include <string>
#include <sstream>
#include <algorithm>
#include <cctype>

#include "game_manager.h"
#include "encounter.h"
#include "player.h"
#include "utils.h"
#include "item.h"

using namespace std;

bool isDigit(unsigned char c)
{
    return std::isdigit(c);
}

int strToInt(const std::string& str)
{
    if (str.empty() || !std::all_of(str.begin(), str.end(), isDigit))
    {
        return -1; 
    }

    int ret = 0;
    for (char c : str) 
    {
        ret = ret * 10 + (c - '0');
    }

    return ret;
}

bool getCommand()
{
    GameManager& gameManager = GameManager::getInstance();
    Encounter* currentEncounter = gameManager.currentEncounter;
    Player* player = gameManager.player;

    if (currentEncounter == nullptr)
    {
        utils::clearConsole();
        gameManager.displayAvailableEncounters();
    }

    vector<string> command;
    string input;
    getline(cin, input);
    stringstream ss(input);
    string temp;
    while (ss >> temp)
        command.push_back(temp);

    if (command.empty())
        return true;

    if (command[0] == "exit")
        return false;

    if (currentEncounter == nullptr)
    {
        if (command[0] == "1" || command[0] == "2" || command[0] == "3")
        {
            int idx = std::stoi(command[0]) - 1;
            if (gameManager.availableEncounters[idx] != nullptr)
            {
                gameManager.startEncounter(gameManager.availableEncounters[idx]);
            }
            return true;
        }
    }
    else
    {
        Chest* currentChestRoom = dynamic_cast<Chest*>(currentEncounter);
        Campfire* currentCampfire = dynamic_cast<Campfire*>(currentEncounter);
        Combat* currentCombat = dynamic_cast<Combat*>(currentEncounter);
        MonsterFight* currentMonsterFight = dynamic_cast<MonsterFight*>(currentCombat);

        if (command[0] == "leave" && (currentCombat == nullptr || (currentMonsterFight != nullptr && currentMonsterFight->getCanLeave())))
        {
            gameManager.leaveEncounter();
            return true;
        }

        if (currentChestRoom != nullptr)
        {
            if (command[0] == "open" && !currentChestRoom->getIsOpen())
            {
                currentChestRoom->openChest();
                return true;
            }
        }
        if (currentCampfire != nullptr)
        {
            if (!currentCampfire->getIsUsed())
            {
                if (command[0] == "rest")
                {
                    currentCampfire->healPlayer();
                    return true;
                }
                else if (command[0] == "upgrade")
                {
                    currentCampfire->increasePlayerDiceLuck();
                    return true;
                }
            }
        }
        if (currentCombat != nullptr)
        {
            int idx = strToInt(command[0]);
            if (idx != -1)
            {
                idx--;
                Item* itemToUse = player->inventory[idx];
                ItemProxy itemProxy(player, itemToUse, currentCombat);
                itemProxy.tryUseItem();
                return true;
            }
            else if (command[0] == "next")
            {
                currentCombat->nextTurn();
            }
        }
    }

    return true;
}

int main()
{
    while (getCommand()) {}

    return 0;
}