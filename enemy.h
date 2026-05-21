#ifndef ENEMY_H
#define ENEMY_H

#include <string>
#include <iostream>
#include <vector>
#include <memory>

#include "utils.h"
#include "player.h"
#include "game_manager.h"

class Enemy;

class Ability 
{
public:
    virtual ~Ability() {}
    virtual void setupAbility() = 0;
    virtual void declareAbility(Enemy* enemy) = 0;
    virtual void performAbility(Player* p) = 0;
};

class Enemy
{
private:
    std::string name;
    int maxHealth;
    int health;
    std::vector<std::shared_ptr<Ability>> abilities;
    Ability* declaredAbility;

public:
    Enemy(std::string name, int maxHealth, std::vector<std::shared_ptr<Ability>> abilities) : maxHealth(maxHealth), name(name), health(maxHealth), abilities(abilities), declaredAbility(nullptr) {}
    // ~Enemy()
    // {
    //     for (Ability*& it : abilities)
    //     {
    //         delete it;
    //         it = nullptr;
    //     }
    // }

    int getHealth() const
    {
        return health;
    }

    std::string getName() const
    {
        return name;
    }

    void takeDamage(int damage)
    {
        health -= damage;
    }

    void displayInfo() const
    {
        std::cout << name << "\n";
        std::cout << "Health: " << health << "/" << maxHealth << "\n";
    }

    void setupAbility()
    {
        int idx = utils::randomRange(0, abilities.size()-1);
        declaredAbility = abilities[idx].get();
        declaredAbility->setupAbility();
    }

    void declareAbility()
    {
        if (declaredAbility == nullptr)
            return;

        declaredAbility->declareAbility(this);
        std::cout<<"\n\n";
    }

    void performAbiliy()
    {
        if (declaredAbility == nullptr)
            return;

        declaredAbility->performAbility(GameManager::getInstance().player);
    }
};

class AbilityDamage : public Ability
{
private:
    int minDamage, maxDamage, damage;
public:
    AbilityDamage(int minDmg, int maxDmg) : minDamage(minDmg), maxDamage(maxDmg) {}

    void setupAbility() override
    {
        damage = utils::randomRange(minDamage, maxDamage);
    }

    void declareAbility(Enemy* enemy) override
    {
        std::cout << enemy->getName() << " plans to attack for " << damage << " damage!";
    }

    void performAbility(Player* player) override
    {
        player->takeDamage(damage);
    }
};

class EnemyCreator
{
public:
    template <typename T>
    Enemy* createEnemy()
    {
        int maxHealth = utils::randomRange(T::maxHealthLow, T::maxHealthHigh);
        Enemy* enemy = new Enemy(T::name, maxHealth, T::abilities);

        return enemy;
    }
};

struct Goblin 
{
    Goblin() = delete;
    static inline const std::string name = "Goblin";
    static constexpr int maxHealthLow = 8;
    static constexpr int maxHealthHigh = 12;
    static inline const std::vector<std::shared_ptr<Ability>> abilities = { std::make_shared<AbilityDamage>(1, 5)};
};

struct Golem
{
    Golem() = delete;
    static inline const std::string name = "Golem";
    static constexpr int maxHealthLow = 25;
    static constexpr int maxHealthHigh = 30;
    static inline const std::vector<std::shared_ptr<Ability>> abilities = { std::make_shared<AbilityDamage>(3, 6),  std::make_shared<AbilityDamage>(3, 6),  std::make_shared<AbilityDamage>(15, 15)};
};

struct IceWizard
{
    IceWizard() = delete;
    static inline const std::string name = "Ice Wizard";
    static constexpr int maxHealthLow = 15;
    static constexpr int maxHealthHigh = 20;
    static inline const std::vector<std::shared_ptr<Ability>> abilities = { std::make_shared<AbilityDamage>(3, 6),  std::make_shared<AbilityDamage>(8, 10)};
};

struct Vampire 
{
    Vampire() = delete;
    static inline const std::string name = "Vampire";
    static constexpr int maxHealthLow = 15;
    static constexpr int maxHealthHigh = 15;
    static inline const std::vector<std::shared_ptr<Ability>> abilities = { std::make_shared<AbilityDamage>(5, 10)};
};

struct Dragon 
{
    Dragon() = delete;
    static inline const std::string name = "Dragon";
    static constexpr int maxHealthLow = 50;
    static constexpr int maxHealthHigh = 50;
    static inline const std::vector<std::shared_ptr<Ability>> abilities = { std::make_shared<AbilityDamage>(30, 30), std::make_shared<AbilityDamage>(6, 8), 
        std::make_shared<AbilityDamage>(3, 5),  std::make_shared<AbilityDamage>(3, 5),  std::make_shared<AbilityDamage>(3, 5)};
};

#endif