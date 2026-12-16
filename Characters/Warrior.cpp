#include "Characters/Warrior.h"
#include <iostream>
#include <algorithm>
#include <ostream>
#include <istream>
#include <iomanip>
#include <cstddef>

using namespace std;

Warrior::Warrior()
{
    damage = 20;
    health = 30;
    armor = 15;
}

Warrior::Warrior(string name, unsigned int lvl) : Warrior()
{
    this->name = name;

    for (unsigned int i = 1; i < lvl; i++)
    {
        LvlUp();
    }
}

Warrior::~Warrior()
{
    cout << name << " пал смертью храбрых" << endl;
}

void Warrior::Create()
{
    cout << "Вы создали воина\nЗадайте имя игрока\n";
    cin >> name;

    GetWeapon();
}

void Warrior::GetInfo()
{
    NPC::GetInfo();
    cout << "Сила " << strenght << endl;
}

Weapon& Warrior::GetWeapon()
{
    if (weapons.empty())
    {
        Weapon weapon;
        weapon.damage = 1;
        weapon.name = "Кулаки";
        weapons.push_back(weapon);

        cout << name << " взял в руки оружие " << weapons.back().name << endl;
        cout << "Добавка к урону = " << weapons.back().damage << endl;
    }

    return weapons.back();
}

void Warrior::AddWeapon(string name, int damage)
{
    Weapon weapon;
    weapon.name = name;
    weapon.damage = damage;

    weapons.push_back(weapon);
}

void Warrior::Recalculate()
{
    damage += (1 + lvl * strenght * 0.1);
    health += (1 + lvl * strenght * 0.1);
    armor += (1 + lvl * strenght * 0.1);
}

void Warrior::SortWeapons()
{
    sort(weapons.begin(), weapons.end(),
        [](const Weapon& a, const Weapon& b)
        {
            return a < b;
        });
}

void Warrior::BestWeapon()
{
    if (weapons.empty())
    {
        cout << "Нет доступного оружия." << endl;
        return;
    }

    auto bestWeapon = max_element(
        weapons.begin(),
        weapons.end(),
        [](const Weapon& a, const Weapon& b)
        {
            return a < b;
        });

    cout << "Лучшее оружие: " << bestWeapon->name
         << ", Урон: " << bestWeapon->damage
         << ", Качество: " << static_cast<int>(bestWeapon->quality)
         << endl;
}

void Warrior::EqualWeapons()
{
    if (weapons.size() < 2)
    {
        cout << "Недостаточно оружия для сравнения." << endl;
        return;
    }

    for (size_t i = 0; i < weapons.size(); ++i)
    {
        for (size_t j = i + 1; j < weapons.size(); ++j)
        {
            if (weapons[i] == weapons[j])
            {
                cout << "Оружие " << weapons[i].name
                     << " и " << weapons[j].name
                     << " одинаковое." << endl;
            }
        }
    }
}

void Warrior::ShowWeapons()
{
    for (const auto& weapon : weapons)
    {
        cout << "Название: " << weapon.name
             << " | Урон: " << weapon.damage
             << " | Качество: " << static_cast<int>(weapon.quality)
             << endl;
    }
}

void Warrior::SaveWarrior(ostream& out) const
{
    out << strenght << '\n' << weapons.size() << '\n';
    for (const Weapon& weapon : weapons)
        out << quoted(weapon.name) << ' ' << weapon.damage << ' '
            << static_cast<int>(weapon.quality) << '\n';
}

bool Warrior::LoadWarrior(istream& in)
{
    size_t count = 0;
    if (!(in >> strenght >> count) || count > 1000) return false;
    weapons.clear();
    for (size_t i = 0; i < count; ++i)
    {
        Weapon weapon;
        int quality = 0;
        if (!(in >> quoted(weapon.name) >> weapon.damage >> quality) || quality < 0 || quality > 5)
            return false;
        weapon.quality = static_cast<WeaponQuality>(quality);
        weapons.push_back(weapon);
    }
    return true;
}

void Warrior::Save(ostream& out) const { NPC::Save(out); SaveWarrior(out); }
bool Warrior::Load(istream& in) { return NPC::Load(in) && LoadWarrior(in); }
