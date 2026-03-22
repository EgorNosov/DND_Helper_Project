#include "Warrior.h"

Warrior::Warrior()
    : Character(), strength(5)
{
}

Warrior::Warrior(int id, const std::string& name, int level, int maxHp, int armorClass, int strength)
    : Character(id, name, level, maxHp, armorClass), strength(strength)
{
    if (strength <= 0)
        throw GameException("Strength must be greater than 0.");
}

Warrior::~Warrior()
{
}

int Warrior::GetStrength() const
{
    return strength;
}

void Warrior::SetStrength(int strength)
{
    if (strength <= 0)
        throw GameException("Strength must be greater than 0.");

    this->strength = strength;
}

int Warrior::Attack() const
{
    int weaponBonus = inventory.GetTotalBonusByType("Weapon");
    return strength + (level * 2) + weaponBonus;
}

std::string Warrior::GetClassName() const
{
    return "Warrior";
}