#pragma once

#include "Characters/NPC.h"
#include "Items/Weapon.h"
#include <vector>
#include <string>
#include <iosfwd>

class Warrior : virtual public NPC
{
protected:
    short strenght{21};
    std::vector<Weapon> weapons;
    void SaveWarrior(std::ostream& out) const;
    bool LoadWarrior(std::istream& in);

public:
    Warrior();
    Warrior(std::string name, unsigned int lvl = 1);
    ~Warrior() override;

    void Create() override;
    void GetInfo() override;
    short GetStrength() const { return strenght; }

    Weapon& GetWeapon();
    void AddWeapon(std::string name, int damage);

    void Recalculate();
    void SortWeapons();
    void BestWeapon();
    void EqualWeapons();
    void ShowWeapons();
    void Save(std::ostream& out) const override;
    bool Load(std::istream& in) override;
    PlayerClass GetClass() const override { return PlayerClass::warrior; }
};
