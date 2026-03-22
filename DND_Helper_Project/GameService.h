#pragma once
#include <string>
#include <vector>
#include "DatabaseManager.h"
#include "ILogger.h"
#include "DiceExpression.h"
#include "Item.h"

class GameService
{
private:
    DatabaseManager* db;
    ILogger* logger;

public:
    GameService(DatabaseManager* db, ILogger* logger);
    ~GameService();

    void AddCharacter(std::string name, std::string classType, int level, int hp, int ac);
    std::vector<std::string> GetAllCharacters();
    bool UpdateCharacterLevel(int id, int newLevel);
    bool DeleteCharacter(int id);

    void AddItem(int characterId, std::string name, std::string type, int bonus, double weight);
    bool AddItemToCharacter(int characterId, const Item& item);
    std::vector<std::string> GetCharacterItemsJoin();

    void PrintCharacters();
    void PrintItemsJoin();

    int RollDice(const DiceExpression& dice);
    std::vector<std::string> GetDiceRollHistory();
};