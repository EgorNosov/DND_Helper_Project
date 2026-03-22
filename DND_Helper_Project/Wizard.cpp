#include "Wizard.h"

Wizard::Wizard()
    : Character(), intelligence(5), mana(10)
{
}

Wizard::Wizard(int id, const std::string& name, int level, int maxHp, int armorClass, int intelligence, int mana)
    : Character(id, name, level, maxHp, armorClass), intelligence(intelligence), mana(mana)
{
    if (intelligence <= 0)
        throw GameException("Intelligence must be greater than 0.");

    if (mana < 0)
        throw GameException("Mana cannot be negative.");
}

Wizard::~Wizard()
{
}

int Wizard::GetIntelligence() const
{
    return intelligence;
}

int Wizard::GetMana() const
{
    return mana;
}

void Wizard::SetIntelligence(int intelligence)
{
    if (intelligence <= 0)
        throw GameException("Intelligence must be greater than 0.");

    this->intelligence = intelligence;
}

void Wizard::SetMana(int mana)
{
    if (mana < 0)
        throw GameException("Mana cannot be negative.");

    this->mana = mana;
}

int Wizard::Attack() const
{
    int spellBonus = inventory.GetTotalBonusByType("SpellFocus");
    return (intelligence * 2) + level + spellBonus;
}

std::string Wizard::GetClassName() const
{
    return "Wizard";
}