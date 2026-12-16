#pragma once

#include "Characters/NPC.h"
#include <memory>
#include <string>

class Player
{
private:
    std::unique_ptr<NPC> currentCharecter{nullptr};

public:
    void Create(std::unique_ptr<NPC> character);
    NPC* GetCharacter();
    void GetInfo();
    void SetCharacter(std::unique_ptr<NPC> character);
    bool Save(const std::string& filename) const;
    bool Load(const std::string& filename);
};
