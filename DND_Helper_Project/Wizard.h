#pragma once
#include "Character.h"

class Wizard : public Character
{
private:
    int intelligence;
    int mana;

public:
    Wizard();
    Wizard(int id, const std::string& name, int level, int maxHp, int armorClass, int intelligence, int mana);
    ~Wizard() override;

    int GetIntelligence() const;
    int GetMana() const;

    void SetIntelligence(int intelligence);
    void SetMana(int mana);

    int Attack() const override;
    std::string GetClassName() const override;
};