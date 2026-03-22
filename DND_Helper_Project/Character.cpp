#include "Character.h"

Character::Character() : id(0), name("Unknown"), level(1), maxHp(10), currentHp(10), armorClass(10)
{
}

Character::Character(int id, const std::string& name, int level, int maxHp, int armorClass) : id(id), name(name), level(level), maxHp(maxHp), currentHp(maxHp), armorClass(armorClass)
{
    if (level <= 0)
        throw GameException("Level must be greater than 0.");

    if (maxHp <= 0)
        throw GameException("Max HP must be greater than 0.");

    if (armorClass <= 0)
        throw GameException("Armor Class must be greater than 0.");
}

Character::~Character()
{
}

int Character::GetId() const
{
    return id;
}

std::string Character::GetName() const
{
    return name;
}

int Character::GetLevel() const
{
    return level;
}

int Character::GetMaxHp() const
{
    return maxHp;
}

int Character::GetCurrentHp() const
{
    return currentHp;
}

int Character::GetArmorClass() const
{
    return armorClass;
}

void Character::SetName(const std::string& name)
{
    if (name.empty())
        throw GameException("Character name cannot be empty.");

    this->name = name;
}

void Character::SetLevel(int level)
{
    if (level <= 0)
        throw GameException("Level must be greater than 0.");

    this->level = level;
}

void Character::SetMaxHp(int maxHp)
{
    if (maxHp <= 0)
        throw GameException("Max HP must be greater than 0.");

    this->maxHp = maxHp;

    if (currentHp > this->maxHp)
    {
        currentHp = this->maxHp;
    }
}

void Character::SetCurrentHp(int currentHp)
{
    if (currentHp < 0)
    {
        this->currentHp = 0;
    }
    else if (currentHp > maxHp)
    {
        this->currentHp = maxHp;
    }
    else
    {
        this->currentHp = currentHp;
    }
}

void Character::SetArmorClass(int armorClass)
{
    if (armorClass <= 0)
        throw GameException("Armor Class must be greater than 0.");

    this->armorClass = armorClass;
}

bool Character::IsAlive() const
{
    return currentHp > 0;
}

void Character::TakeDamage(int damage)
{
    if (damage < 0)
        throw GameException("Damage cannot be negative.");

    currentHp -= damage;

    if (currentHp < 0)
    {
        currentHp = 0;
    }
}

void Character::Heal(int amount)
{
    if (amount < 0)
        throw GameException("Heal amount cannot be negative.");

    currentHp += amount;

    if (currentHp > maxHp)
    {
        currentHp = maxHp;
    }
}

Inventory& Character::GetInventory()
{
    return inventory;
}

const Inventory& Character::GetInventory() const
{
    return inventory;
}

void Character::AddItem(const Item& item)
{
    inventory.AddItem(item);
}

Character& Character::operator+(int bonusHp)
{
    if (bonusHp <= 0)
        throw GameException("Bonus HP must be greater than 0.");

    maxHp += bonusHp;
    currentHp += bonusHp;

    if (currentHp > maxHp)
    {
        currentHp = maxHp;
    }

    return *this;
}