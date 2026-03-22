#pragma once
#include <string>
#include "Inventory.h"
#include "GameException.h"

class Character
{
protected:
    int id;
    std::string name;
    int level;
    int maxHp;
    int currentHp;
    int armorClass;
    Inventory inventory;

public:
    Character();
    Character(int id, const std::string& name, int level, int maxHp, int armorClass);
    virtual ~Character();

    int GetId() const;
    std::string GetName() const;
    int GetLevel() const;
    int GetMaxHp() const;
    int GetCurrentHp() const;
    int GetArmorClass() const;

    void SetName(const std::string& name);
    void SetLevel(int level);
    void SetMaxHp(int maxHp);
    void SetCurrentHp(int currentHp);
    void SetArmorClass(int armorClass);

    bool IsAlive() const;
    void TakeDamage(int damage);
    void Heal(int amount);

    Inventory& GetInventory();
    const Inventory& GetInventory() const;
    void AddItem(const Item& item);

    virtual int Attack() const = 0;
    virtual std::string GetClassName() const = 0;

    Character& operator+(int bonusHp);
};