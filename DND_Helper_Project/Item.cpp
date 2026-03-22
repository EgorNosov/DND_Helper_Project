#include "Item.h"

Item::Item()
    : id(0), name("Unknown Item"), type("Misc"), bonusValue(0), weight(0.0)
{
}

Item::Item(int id, const std::string& name, const std::string& type, int bonusValue, double weight)
    : id(id), name(name), type(type), bonusValue(bonusValue), weight(weight)
{
}

Item::~Item()
{
}

int Item::GetId() const
{
    return id;
}

std::string Item::GetName() const
{
    return name;
}

std::string Item::GetType() const
{
    return type;
}

int Item::GetBonusValue() const
{
    return bonusValue;
}

double Item::GetWeight() const
{
    return weight;
}

void Item::SetName(const std::string& name)
{
    this->name = name;
}

void Item::SetType(const std::string& type)
{
    this->type = type;
}

void Item::SetBonusValue(int bonusValue)
{
    this->bonusValue = bonusValue;
}

void Item::SetWeight(double weight)
{
    if (weight >= 0.0)
    {
        this->weight = weight;
    }
}