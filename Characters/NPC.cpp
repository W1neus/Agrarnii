#include "Characters/NPC.h"
#include <iostream>
#include <iomanip>
#include <istream>
#include <ostream>

using namespace std;

unsigned int NPC::GetDamage()
{
    return damage;
}

unsigned int NPC::GetHealth()
{
    return health;
}

void NPC::SetHealth(unsigned int health)
{
    this->health = health;
}

void NPC::GetInfo()
{
    cout << "Имя: " << name << endl;
    cout << "Здоровье: " << health << endl;
    cout << "Урон: " << damage << endl;
    cout << "Уровень: " << lvl << endl;
    cout << "Броня: " << armor << endl;
}
void NPC::SetEvents(GameEvents &events)
{
    this->events = &events;
}

void NPC::Create()
{
}

void NPC::Save(ostream &out) const
{
    out << quoted(name) << '\n'
        << lvl << '\n'
        << health << '\n'
        << damage << '\n'
        << armor << '\n'
        << isEnemy << '\n';
}

bool NPC::Load(istream &in)
{
    return static_cast<bool>(in >> quoted(name) >> lvl >> health >> damage >> armor >> isEnemy);
}

void NPC::SetName(const string &value) { name = value; }
const string &NPC::GetName() const { return name; }
short NPC::GetLevel() const { return lvl; }
unsigned int NPC::GetArmor() const { return armor; }

// Интерфейс - программный контракт определящий операции, доступные другим компонентам программы
void NPC::LvlUp()
{
    lvl += 1;
    Recalculate();
    if (events != nullptr)
        events->NotifyLvlUp(name, lvl);
}

void NPC::Recalculate()
{
    damage += (1 + lvl * 0.1);
    health += (1 + lvl * 0.1);
    armor += (1 + lvl * 0.1);
}

void TakeDamage(NPC *npc, unsigned int damage)
{
    npc->SetHealth(npc->GetHealth() - damage);
    cout << npc->name << " получил урон " << damage << endl;
    cout << "Оставшееся здоровье =" << npc->GetHealth() << endl;
}

bool NPC::operator==(const NPC &other) const
{
    return this->lvl == other.lvl;
}

bool NPC::operator!=(const NPC &other) const
{
    return !(*this == other);
}

bool NPC::operator<(const NPC &other) const
{
    return this->lvl < other.lvl;
}

bool NPC::operator>(const NPC &other) const
{
    return other < *this;
}

bool NPC::operator<=(const NPC &other) const
{
    return !(other < *this);
}

bool NPC::operator>=(const NPC &other) const
{
    return !(*this < other);
}
