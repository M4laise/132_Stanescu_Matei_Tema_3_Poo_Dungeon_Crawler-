#ifndef ITEM_H
#define ITEM_H

#include <string>
#include<iostream>

#include"utils.h"

class GameManager;
class Player;
class Encounter;
class Combat;

class Item
{
private:
    std::string name;
    int minRoll;
    int energyReq;
    bool canUse;

protected:
    virtual void itemAbility() = 0;

public:
    std::string displayName;
    Item(std::string n, int mR, int eR) : name(n), minRoll(mR), energyReq(eR), canUse(true) {}
    virtual ~Item() {}

    void useItem();

    std::string getName() const
    {
        return name;
    }
    int getMinRoll() const
    {
        return minRoll;
    }
    int getEnergyReq() const
    {
        return energyReq;
    }
    bool getCanUse() const
    {
        return canUse;
    }
    void resetCanUse()
    {
        canUse = true;
    }
};

class Weapon : public Item
{
private:
    int damage;
public:
    Weapon(std::string name, int minRoll, int damage, int energyReq) : Item(name, minRoll, energyReq), damage(damage) 
    {
        Item::displayName = name + "  Damage:" + std::to_string(damage) + "  Roll:" + std::to_string(minRoll) + "  Energy:" + std::to_string(energyReq);
    }

    void itemAbility() override;

    int getDamage() const
    {
        return damage;
    }

    static std::string getItemTypeName()
    {
        return "Sword";
    }
};

class Shield : public Item
{
private:
    int block;
public:
    Shield(std::string name, int minRoll, int block, int energyReq) : Item(name, minRoll, energyReq), block(block) 
    {
        Item::displayName = name + "  Block:" + std::to_string(block) + "  Roll:" + std::to_string(minRoll) + "  Energy:" + std::to_string(energyReq);
    }

    void itemAbility() override;

    int getBlock() const
    {
        return block;
    }

    static std::string getItemTypeName()
    {
        return "Shield";
    }
};

template <typename T>
class ItemFactory
{
    public:
        T* woodenItem() { return new T("Wooden " + T::getItemTypeName(), 7, 3, 1); }
        T* copperItem() { return new T("Copper " + T::getItemTypeName(), 10, 5, 1); }
        T* silverItem() { return new T("Silver " + T::getItemTypeName(), 5, 8, 2); }
        T* goldItem() { return new T("Gold " + T::getItemTypeName(), 15, 10, 3); }
};

class ItemProxy
{
private:
    Player* player;
    Item* item;
    Combat* combatEncounter;
public:
    ItemProxy(Player* p, Item* i, Combat* c) : player(p), item(i), combatEncounter(c) {}

    void tryUseItem();
};

#endif