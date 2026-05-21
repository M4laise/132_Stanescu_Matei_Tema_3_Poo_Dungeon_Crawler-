#ifndef PLAYER_H
#define PLAYER_H

#include <vector>
#include <iostream>

#include "item.h"
#include "utils.h"

class Player
{
private:
    int maxHealth;
    int health;
    int currentBlock;
    int diceLuck;
    int maxEnergy;
    int energy;

public:
    std::vector<Item*> inventory;

    Player(int mH, int mE) : maxHealth(mH), health(maxHealth), diceLuck(0), currentBlock(0), maxEnergy(mE), energy(maxEnergy) {}
    ~Player()
    {
        for (Item*& item : inventory)
        {
            delete item;
            item = nullptr;
        }
    }

    int getHealth() const
    {
        return health;
    }

    void takeDamage(int damage)
    {
        int tempBlock = currentBlock;
        currentBlock -= damage;
        if (currentBlock < 0)
            currentBlock = 0;
        damage -= tempBlock;

        if (damage <= 0)
            return;

        health -= damage;
    }

    void displayItems()
    {
        for (int i = 0; i < inventory.size(); i++)
        {
            std::string displayInfo = inventory[i]->displayName;
            if (!inventory[i]->getCanUse())
            {
                displayInfo += "  [Used]";
            }

            std::cout << i+1 << ". " << displayInfo << "\n";
        }

        std::cout << "\n";
    }

    void resetWeaponUse()
    {
        for (Item* it : inventory)
        {
            it->resetCanUse();
        }
    }

    int getEnergy() const
    {
        return energy;
    }

    void resetEnergy()
    {
        energy = maxEnergy;
    }

    void decreaseEnergy(int amount)
    {
        energy -= amount;
    }

    void addItem(Item* item)
    {
        inventory.push_back(item);
    }

    void setBlock(int block)
    {
        currentBlock = block;
    }

    void addBlock(int block)
    {
        currentBlock += block;
    }

    void displayInfo() const
    {
        std::cout << "Player | Health:" << health << "/" << maxHealth;

        if (currentBlock > 0)
        {
            std::cout << " Block:" << currentBlock;
        }
        std::cout << "\n";

        std::cout << "Energy: " << energy << "/" << maxEnergy << "\n\n";
    }

    void increaseDiceLuck(int amount)
    {
        diceLuck += amount;
    }

    int getDiceLuck() const
    {
        return diceLuck;
    }

    int getMaxHealth() const
    {
        return maxHealth;
    }

    int rollDice() const
    {
        int diceRoll = utils::randomRange(1,20);
        diceRoll += diceLuck;
        return diceRoll;
    }
};

#endif