#ifndef PLAYER_H
#define PLAYER_H

#include <vector>
#include <iostream>

#include "item.h"

class Player
{
private:
    int maxHealth;
    int health;
    int currentBlock;
    int diceLuck;

public:
    std::vector<Item*> inventory;

    Player(int mH) : maxHealth(mH), health(maxHealth), diceLuck(0), currentBlock(0) {}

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
            std::cout << i+1 << ". " << inventory[i]->displayName << "\n";
        }

        std::cout << "\n\n";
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
        std::cout << "Player Health: " << health << "/" << maxHealth << "\n";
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
};

#endif