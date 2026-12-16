#pragma once

#include "Characters/Warrior.h"
#include "Characters/Wizard.h"

class Paladin : public Warrior, public Wizard
{
public:
    Paladin();
    ~Paladin() override;

    void Create() override;
    void GetInfo() override;
    void Save(std::ostream& out) const override;
    bool Load(std::istream& in) override;
    PlayerClass GetClass() const override { return PlayerClass::paladin; }
};
