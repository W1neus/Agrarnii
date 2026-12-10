#include "warrior.h"
#include <iostream>
#include <algorithm>

using namespace std;

Warrior::Warrior()
{
    damage = 20;
    health = 30;
    armor = 15;
}

Warrior::Warrior(string name, unsigned int lvl)
{
    this->name = name;
    for (size_t i = 0; i < lvl - 1; i++)
    {
        LvlUp();
    }
    this->lvl = lvl;
}

Warrior::~Warrior()
{
    cout << name << " пал смертью храбрых" << endl;
}

void Warrior::Create()
{
    cout << "Вы создали война\nЗадайте имя игрока\n";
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
        cout << "Добавка к урона = " << weapons.back().damage << endl;
    }

    return weapons.back();
}

void Warrior::Recalculate()
{
    damage += (1 + lvl * strenght * 0.1);
    health += (1 + lvl * strenght * 0.1);
    armor += (1 + lvl * strenght * 0.1);
}

//Дз добавить хаотично 5 разных видов оружия потом отсортировать
void Warrior::SortWeapons()
{
    std::sort(weapons.begin(), weapons.end(), [](const Weapon& a, const Weapon& b) {
        return a < b; 
    });
}

void Warrior::BestWeapon()
{
    if (!weapons.empty())
    {
        auto bestWeapon = std::max_element(weapons.begin(), weapons.end(), [](const Weapon& a, const Weapon& b) {
            return a < b; 
        });

        if (bestWeapon != weapons.end())
        {
            cout << "Лучшее оружие: " << bestWeapon->name << ", Урон: " << bestWeapon->damage << ", Качество: " << static_cast<int>(bestWeapon->quality) << endl;
        }
    }
}