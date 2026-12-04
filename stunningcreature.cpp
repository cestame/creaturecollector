#include "stunningcreature.h"
#include <cstdlib>
#include <iostream>

StunningCreature::StunningCreature()
    : Character("Stunning Creature", 80, 60)
{
    usedStun = false;
}

int StunningCreature::fightBack()
{
    usedStun = false;

    int roll = std::rand() % 100;
    int stunChance = 65;

    if (health < 20) {
        stunChance = 85;
    }

    if (roll < stunChance && mana >= 5) {
        mana -= 5;
        usedStun = true;

        std::cout << name
                  << " stuns you! You lose your next turn.\n";

        return 0;
    }
    else {
        std::cout << name << " attacks for 25 damage!\n";
        return 25;
    }
}

bool StunningCreature::didStun() const
{
    return usedStun;
}

void StunningCreature::printArt() const
{
    std::cout << R"(
      /\_/\
     ( o o )
      > ^ <
     /|   |\
      /   \
    )" << "\n";
}