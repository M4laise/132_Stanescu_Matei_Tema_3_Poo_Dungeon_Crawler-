#ifndef ITEM_H
#define ITEM_H

#include <string>
#include<iostream>

#include"utils.h"

class GameManager;
class Player;
class Encounter;

class Item
{
private:
    std::string name;
    
protected:
int minRoll;
virtual void itemAbility() = 0;

public:
    std::string displayName;
    Item(std::string n, int mR) : name(n), minRoll(mR) {}
    virtual ~Item() {}

    void useItem();
};

class Weapon : public Item
{
private:
    int damage;
public:
    Weapon(std::string name, int minRoll, int damage) : Item(name, minRoll), damage(damage) 
    {
        Item::displayName = name + "  Damage: " + std::to_string(damage) + "  Roll: " + std::to_string(minRoll);
    }

    void itemAbility() override;

    int getDamage() const
    {
        return damage;
    }
};

class Shield : public Item
{
private:
    int block;
public:
    Shield(std::string name, int minRoll, int block) : Item(name, minRoll), block(block) 
    {
        Item::displayName = name + "  Block: " + std::to_string(block) + "  Roll: " + std::to_string(minRoll);
    }

    void itemAbility() override;

    int getBlock() const
    {
        return block;
    }
};

#endif