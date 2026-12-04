#ifndef HEALINGCREATURE_H
#define HEALINGCREATURE_H

#include "character.h"

class HealingCreature : public Character {
public:
    HealingCreature();

    int fightBack() override;
    void printArt() const override;
};

#endif