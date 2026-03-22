#include "Inventory.h"
#include <algorithm>

Inventory::Inventory()
{
}

Inventory::~Inventory()
{
}

void Inventory::AddItem(const Item& item)
{
    items.push_back(item);
}

bool Inventory::RemoveItemById(int id)
{
    auto it = std::find_if(items.begin(), items.end(),
        [id](const Item& item)
        {
            return item.GetId() == id;
        });

    if (it != items.end())
    {
        items.erase(it);
        return true;
    }

    return false;
}

const std::vector<Item>& Inventory::GetItems() const
{
    return items;
}

double Inventory::GetTotalWeight() const
{
    double total = 0.0;

    for (const Item& item : items)
    {
        total += item.GetWeight();
    }

    return total;
}

int Inventory::GetTotalBonusByType(const std::string& type) const
{
    int total = 0;

    for (const Item& item : items)
    {
        if (item.GetType() == type)
        {
            total += item.GetBonusValue();
        }
    }

    return total;
}

bool Inventory::IsEmpty() const
{
    return items.empty();
}