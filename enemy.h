#ifndef ENEMY_H
#define ENEMY_H

#include <string>
#include <iostream>

class Enemy
{
private:
    std::string name;
    int maxHealth;
    int health;

public:
    Enemy(int mH, std::string n) : maxHealth(mH), name(n), health(maxHealth) {}

    int getHealth() const
    {
        return health;
    }

    void takeDamage(int damage)
    {
        health -= damage;
    }

    void displayInfo() const
    {
        std::cout << name << "\n";
        std::cout << "Health: " << health << "/" << maxHealth << "\n\n\n";
    }
};

#endif