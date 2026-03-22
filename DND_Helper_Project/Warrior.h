#pragma once
#include "Character.h"

class Warrior : public Character
{
private:
    int strength;

public:
    Warrior();
    Warrior(int id, const std::string& name, int level, int maxHp, int armorClass, int strength);
    ~Warrior() override;

    int GetStrength() const;
    void SetStrength(int strength);

    int Attack() const override;
    std::string GetClassName() const override;
};