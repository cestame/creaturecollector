#include "character.h"

Character::Character(std::string startingName, int startingHealth, int startingMana)
{
    name = startingName;
    health = startingHealth;
    mana = startingMana;
}

Character::~Character()
{
}

std::string Character::getName() const
{
    return name;
}

int Character::getHealth() const
{
    return health;
}

void Character::takeDamage(int damage)
{
    if (damage > 0) {
        health -= damage;
    }

    if (health < 0) {
        health = 0;
    }
}

bool Character::isDefeated() const
{
    return health <= 0 || mana <= 0;
}