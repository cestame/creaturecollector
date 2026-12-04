#ifndef STUNNINGCREATURE_H
#define STUNNINGCREATURE_H

#include "character.h"

class StunningCreature : public Character {
private:
    bool usedStun;

public:
    StunningCreature();

    int fightBack() override;
    void printArt() const override;
    bool didStun() const;
};

#endif