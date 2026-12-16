#pragma once

#include <string>
#include <iosfwd>
#include "Characters/PlayerClass.h"
#include "Game/GameEvents.h"

class NPC
{
protected:
    std::string name{"npc"};
    unsigned int damage{2};
    unsigned int health{10};
    short lvl = 1;
    unsigned int armor = 5;

private:
    bool isEnemy = true;
    GameEvents* events = nullptr;

public:
    void SetEvents(GameEvents& events);
    virtual ~NPC() = default;

    unsigned int GetDamage();
    unsigned int GetHealth();
    void SetHealth(unsigned int health);

    virtual void GetInfo();
    virtual void Create();
    virtual void Save(std::ostream& out) const;
    virtual bool Load(std::istream& in);
    virtual PlayerClass GetClass() const { return PlayerClass::none; }
    void SetName(const std::string& value);
    const std::string& GetName() const;
    short GetLevel() const;
    unsigned int GetArmor() const;
    void LvlUp();
    void Recalculate();

    friend void TakeDamage(NPC *npc, unsigned int damage);

    bool operator==(const NPC &other) const;
    bool operator!=(const NPC &other) const;
    bool operator<(const NPC &other) const;
    bool operator>(const NPC &other) const;
    bool operator<=(const NPC &other) const;
    bool operator>=(const NPC &other) const;
};

void TakeDamage(NPC *npc, unsigned int damage);
