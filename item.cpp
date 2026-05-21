#include "item.h"

#include <string>

#include "game_manager.h"
#include "encounter.h"
#include "player.h"

void Item::useItem()
{
    // Encounter* currentEncounter = GameManager::getInstance().currentEncounter;
    // Combat* currentCombat = dynamic_cast<Combat*>(currentEncounter);
    // Player* player = GameManager::getInstance().player;

    // int diceRoll = player->rollDice();

    // if (diceRoll >= minRoll)
    // {
    //     itemAbility();
    //     currentCombat->updateDisplay();
    //     std::cout << "You rolled " << diceRoll << "! Item used successfully.\n";
    // }
    // else
    // {
    //     currentCombat->updateDisplay();
    //     std::cout << "You rolled " << diceRoll << "! Item was not used.\n";
    // }

    itemAbility();

    canUse = false;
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

void ItemProxy::tryUseItem()
{
    if (item->getCanUse())
    {
        if (player->getEnergy() >= item->getEnergyReq())
        {
            int diceRoll = player->rollDice();
            
            if (diceRoll < 20)
                player->decreaseEnergy(item->getEnergyReq());

            if (diceRoll >= item->getMinRoll())
            {
                item->useItem();
                if (combatEncounter->updateDisplay())
                {
                    std::cout << "You rolled " << diceRoll << "! Item used successfully.\n";
                    if (diceRoll >= 20)
                        std::cout << "You rolled over 20! Energy was not spent!\n";
                }
            }
            else
            {
                if (combatEncounter->updateDisplay())
                    std::cout << "You rolled " << diceRoll << "! Item was not used.\n";
            }
        }
        else
        {
            combatEncounter->updateDisplay();
            std::cout << "Not enough Energy!\n";
        }
    }
    else
    {
        combatEncounter->updateDisplay();
        std::cout << "Item already used!\n";
    }
}