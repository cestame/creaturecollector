#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>

class Character {
protected:
    std::string name;
    int health;
    int mana;

public:
    Character(std::string startingName, int startingHealth, int startingMana);
    virtual ~Character();

    std::string getName() const;
    int getHealth() const;
    void takeDamage(int damage);
    bool isDefeated() const;

    virtual int fightBack() = 0;
    virtual void printArt() const = 0;
};

#endif