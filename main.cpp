#include <vector>
#include <iostream>
#include <string>
#include <sstream>

#include "game_manager.h"
#include "encounter.h"
#include "player.h"
#include "utils.h"
#include "item.h"

using namespace std;

bool getCommand()
{
    GameManager& gameManager = GameManager::getInstance();
    Encounter* currentEncounter = gameManager.currentEncounter;
    Combat* currentCombat = dynamic_cast<Combat*>(currentEncounter);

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
            gameManager.startEncounter(gameManager.availableEncounters[idx]);
            return true;
        }
    }
    else
    {
        if (command[0] == "leave")
        {
            utils::clearConsole();
            gameManager.currentEncounter=nullptr;
            return true;
        }
    }

    return true;
}

int main()
{
    while (getCommand())
    {

    }

    return 0;
}