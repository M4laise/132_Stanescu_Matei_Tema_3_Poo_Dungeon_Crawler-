#include "item.h"

#include <string>

#include "game_manager.h"
#include "encounter.h"
#include "player.h"

void Item::useItem()
{
    Encounter* currentEncounter = GameManager::getInstance().currentEncounter;
    Combat* currentCombat = dynamic_cast<Combat*>(currentEncounter);
    Player* player = GameManager::getInstance().player;

    int diceRoll = utils::randomRange(1,20);
    diceRoll += player->getDiceLuck();

    if (diceRoll >= minRoll)
    {
        itemAbility();
        currentCombat->updateDisplay();
        std::cout << "You rolled " << diceRoll << "! Item used successfully.\n";
    }
    else
    {
        currentCombat->updateDisplay();
        std::cout << "You rolled " << diceRoll << "! Item was not used.\n";
    }
}

void Weapon::itemAbility() 
{
    Encounter* currentEncounter = GameManager::getInstance().currentEncounter;
    Combat* currentCombat = dynamic_cast<Combat*>(currentEncounter);
    currentCombat->getEnemy()->takeDamage(damage);
}

void Shield::itemAbility()
{
    Player* player = GameManager::getInstance().player;
    player->addBlock(block);
}