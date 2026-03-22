#pragma once
#include <vector>
#include <string>
#include "Item.h"

class Inventory
{
private:
    std::vector<Item> items;

public:
    Inventory();
    ~Inventory();

    void AddItem(const Item& item);
    bool RemoveItemById(int id);
    const std::vector<Item>& GetItems() const;
    double GetTotalWeight() const;
    int GetTotalBonusByType(const std::string& type) const;
    bool IsEmpty() const;
};