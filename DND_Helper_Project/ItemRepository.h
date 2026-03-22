#pragma once
#include "DatabaseManager.h"
#include "Item.h"
#include <vector>

class ItemRepository
{
private:
    DatabaseManager* db;

public:
    ItemRepository(DatabaseManager* db);

    void Create(int characterId, const Item& item);
    std::vector<Item> GetByCharacterId(int characterId);
    void DeleteById(int itemId);
};