#include "Player/Player.h"
#include <utility>
#include <fstream>
#include "Characters/CharacterFactory.h"

using namespace std;

void Player::Create(unique_ptr<NPC> character)
{
    currentCharecter = move(character);
    currentCharecter->Create();
}

NPC* Player::GetCharacter()
{
    return currentCharecter.get();
}

void Player::GetInfo()
{
    if (currentCharecter)
    {
        currentCharecter->GetInfo();
    }
}

void Player::SetCharacter(unique_ptr<NPC> character)
{
    currentCharecter = move(character);
}

bool Player::Save(const string& filename) const
{
    if (!currentCharecter) return false;
    ofstream file(filename, ios::trunc);
    if (!file) return false;
    file << "AGRARNII_SAVE_V1\n" << static_cast<int>(currentCharecter->GetClass()) << '\n';
    currentCharecter->Save(file);
    file.close();
    return static_cast<bool>(file);
}

bool Player::Load(const string& filename)
{
    ifstream file(filename);
    if (!file) return false;
    string version;
    int type = 0;
    if (!(file >> version >> type) || version != "AGRARNII_SAVE_V1" || type < 1 || type > 3)
        return false;
    auto hero = CreateCharacter(static_cast<PlayerClass>(type));
    if (!hero || !hero->Load(file)) return false;
    currentCharecter = move(hero);
    return true;
}
