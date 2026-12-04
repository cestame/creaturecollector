#include "healingcreature.h"
#include <cstdlib>
#include <iostream>

HealingCreature::HealingCreature()
    : Character("Healing Creature", 40, 20)
{
}

int HealingCreature::fightBack()
{
    int roll = std::rand() % 100;
    int healChance = 25;

    if (health < 20) {
        healChance = 75;
    }

    if (roll < healChance && mana >= 5 && health < 40) {
        mana -= 5;

        int previousHealth = health;
        health += 10;

        if (health > 40) {
            health = 40;
        }

        std::cout << name << " heals for "
                  << health - previousHealth << " health!\n";

        return 0;
    }
    else {
        std::cout << name << " attacks for 10 damage!\n";
        return 10;
    }
}

void HealingCreature::printArt() const
{
    std::cout << R"(
       (\_/)
       (o.o)
       / + \
      (_   _)
    )" << "\n";
}