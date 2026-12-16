#include "Characters/Wizard.h"
#include <iostream>
#include <algorithm>
#include <ostream>
#include <istream>
#include <iomanip>
#include <cstddef>

using namespace std;

Wizard::Wizard()
{
    damage = 27;
    health = 21;
    armor = 10;
}

Wizard::Wizard(string name, unsigned int lvl) : Wizard()
{
    this->name = name;
    for (unsigned int i = 1; i < lvl; i++)
    {
        LvlUp();
    }
}

Wizard::~Wizard()
{
    cout << name << " испускает дух" << endl;
}

void Wizard::Create()
{
    cout << "Вы создали Мага\nЗадайте имя игрока\n";
    cin >> name;

    LearnSpell();
}

void Wizard::GetInfo()
{
    NPC::GetInfo();
    cout << "Интеллект: " << intellect << endl;
}

Spell& Wizard::LearnSpell()
{
    if (spells.empty())
    {
        Spell spell;
        spell.damage = 1;
        spell.name = "Вспышка";
        spells.push_back(spell);

        cout << name << " Изучил заклинение " << spells.back().name << endl;
        cout << "Добавка к урону = " << spells.back().damage << endl;
    }

    return spells.back();
}

void Wizard::AddSpell(string name, unsigned int damage)
{
    Spell spell;
    spell.name = name;
    spell.damage = damage;
    spells.push_back(spell);
}

void Wizard::Recalculate()
{
    damage += (1 + lvl * intellect * 0.1);
    health += (1 + lvl * intellect * 0.1);
    armor += (1 + lvl * intellect * 0.1);
}

void Wizard::SortSpells()
{
    sort(spells.begin(), spells.end(),
        [](const Spell& a, const Spell& b)
        {
            return a < b;
        });
}

void Wizard::BestSpell()
{
    if (spells.empty())
    {
        cout << "Нет доступных заклинаний." << endl;
        return;
    }

    auto bestSpell = max_element(
        spells.begin(), spells.end(),
        [](const Spell& a, const Spell& b)
        {
            return a < b;
        });

    cout << "Лучшее заклинание: " << bestSpell->name
         << ", Урон: " << bestSpell->damage
         << ", Качество: " << static_cast<int>(bestSpell->quality)
         << endl;
}

void Wizard::EqualSpells()
{
    if (spells.size() < 2)
    {
        cout << "Недостаточно заклинаний для сравнения." << endl;
        return;
    }

    for (size_t i = 0; i < spells.size(); ++i)
    {
        for (size_t j = i + 1; j < spells.size(); ++j)
        {
            if (spells[i] == spells[j])
            {
                cout << "Заклинания " << spells[i].name
                     << " и " << spells[j].name
                     << " одинаковые." << endl;
            }
        }
    }
}

void Wizard::ShowSpells()
{
    for (const auto& spell : spells)
    {
        cout << "Название: " << spell.name
             << " | Урон: " << spell.damage
             << " | Качество: " << static_cast<int>(spell.quality)
             << endl;
    }
}

void Wizard::SaveWizard(ostream& out) const
{
    out << intellect << '\n' << spells.size() << '\n';
    for (const Spell& spell : spells)
        out << quoted(spell.name) << ' ' << spell.damage << ' '
            << static_cast<int>(spell.quality) << '\n';
}

bool Wizard::LoadWizard(istream& in)
{
    size_t count = 0;
    if (!(in >> intellect >> count) || count > 1000) return false;
    spells.clear();
    for (size_t i = 0; i < count; ++i)
    {
        Spell spell;
        int quality = 0;
        if (!(in >> quoted(spell.name) >> spell.damage >> quality) || quality < 0 || quality > 5)
            return false;
        spell.quality = static_cast<WeaponQuality>(quality);
        spells.push_back(spell);
    }
    return true;
}

void Wizard::Save(ostream& out) const { NPC::Save(out); SaveWizard(out); }
bool Wizard::Load(istream& in) { return NPC::Load(in) && LoadWizard(in); }
