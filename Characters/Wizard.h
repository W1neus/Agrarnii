#pragma once

#include "Characters/NPC.h"
#include "Items/Spell.h"
#include <vector>
#include <string>
#include <iosfwd>

class Wizard : virtual public NPC
{
protected:
    short intellect{29};
    std::vector<Spell> spells;
    void SaveWizard(std::ostream& out) const;
    bool LoadWizard(std::istream& in);

public:
    Wizard();
    Wizard(std::string name, unsigned int lvl = 1);
    ~Wizard() override;

    void Create() override;
    void GetInfo() override;
    short GetIntellect() const { return intellect; }
    Spell& LearnSpell();
    void AddSpell(std::string name, unsigned int damage);
    void Recalculate();
    void SortSpells();
    void BestSpell();
    void EqualSpells();
    void ShowSpells();
    void Save(std::ostream& out) const override;
    bool Load(std::istream& in) override;
    PlayerClass GetClass() const override { return PlayerClass::wizard; }
};
