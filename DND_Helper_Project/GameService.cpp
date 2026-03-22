
#include "GameService.h"
#include <iostream>
#include <winsqlite/winsqlite3.h>

GameService::GameService(DatabaseManager* db, ILogger* logger)
{
    this->db = db;
    this->logger = logger;
}
GameService::~GameService()
{
}
int printCharactersCallback(void* data, int argc, char** argv, char** colName)
{
    std::cout << argv[0] << ". "
        << argv[1] << " | "
        << argv[2] << " | LVL "
        << argv[3] << " | HP "
        << argv[5] << "/" << argv[4]
        << " | AC " << argv[6] << "\n";

    return 0;
}

int printItemsCallback(void* data, int argc, char** argv, char** colName)
{
    std::cout << argv[0] << " -> "
        << argv[1] << " | "
        << argv[2] << " | bonus "
        << argv[3] << "\n";

    return 0;
}

int printDiceCallback(void* data, int argc, char** argv, char** colName)
{
    std::cout << argv[0] << ". "
        << argv[1] << " = "
        << argv[2] << "\n";

    return 0;
}
void GameService::AddCharacter(std::string name, std::string classType, int level, int hp, int ac)
{
    std::string sql =
        "INSERT INTO Characters(name, classType, level, maxHp, currentHp, armorClass) VALUES('"
        + name + "','"
        + classType + "',"
        + std::to_string(level) + ","
        + std::to_string(hp) + ","
        + std::to_string(hp) + ","
        + std::to_string(ac) + ");";

    sqlite3_exec(db->GetConnection(), sql.c_str(), nullptr, nullptr, nullptr);

    if (logger)
        logger->Log("Character added: " + name);
}
void GameService::PrintCharacters()
{
    std::string sql = "SELECT * FROM Characters;";
    sqlite3_exec(db->GetConnection(), sql.c_str(), printCharactersCallback, nullptr, nullptr);
}
void GameService::AddItem(int characterId, std::string name, std::string type, int bonus, double weight)
{
    std::string sql =
        "INSERT INTO Items(characterId, name, type, bonusValue, weight) VALUES("
        + std::to_string(characterId) + ",'"
        + name + "','"
        + type + "',"
        + std::to_string(bonus) + ","
        + std::to_string(weight) + ");";

    sqlite3_exec(db->GetConnection(), sql.c_str(), nullptr, nullptr, nullptr);

    if (logger)
        logger->Log("Item added: " + name);
}
void GameService::PrintItemsJoin()
{
    std::string sql =
        "SELECT Characters.name, Items.name, Items.type, Items.bonusValue "
        "FROM Characters "
        "JOIN Items ON Characters.id = Items.characterId;";

    sqlite3_exec(db->GetConnection(), sql.c_str(), printItemsCallback, nullptr, nullptr);
}
int GameService::RollDice(const DiceExpression& dice)
{
    std::vector<int> rolls;
    int result = dice.Roll(rolls);

    std::string sql =
        "INSERT INTO DiceRolls(expression, result) VALUES('"
        + dice.ToString() + "',"
        + std::to_string(result) + ");";

    sqlite3_exec(db->GetConnection(), sql.c_str(), nullptr, nullptr, nullptr);

    if (logger != nullptr)
    {
        logger->Log("Dice rolled: " + dice.ToString() + " = " + std::to_string(result));
    }

    return result;
}
std::vector<std::string> GameService::GetDiceRollHistory()
{
    std::vector<std::string> history;

    const char* sql = "SELECT id, expression, result FROM DiceRolls;";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db->GetConnection(), sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        return history;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        int id = sqlite3_column_int(stmt, 0);
        std::string expression = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        int result = sqlite3_column_int(stmt, 2);

        std::string line =
            std::to_string(id) + ". " + expression + " = " + std::to_string(result);

        history.push_back(line);
    }

    sqlite3_finalize(stmt);
    return history;
}
std::vector<std::string> GameService::GetAllCharacters()
{
    std::vector<std::string> characters;

    const char* sql = "SELECT id, name, classType, level, currentHp, maxHp, armorClass FROM Characters;";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db->GetConnection(), sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        return characters;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        int id = sqlite3_column_int(stmt, 0);
        std::string name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        std::string classType = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        int level = sqlite3_column_int(stmt, 3);
        int currentHp = sqlite3_column_int(stmt, 4);
        int maxHp = sqlite3_column_int(stmt, 5);
        int armorClass = sqlite3_column_int(stmt, 6);

        std::string line =
            std::to_string(id) + ". " +
            name + " | " +
            classType + " | Level " +
            std::to_string(level) + " | HP " +
            std::to_string(currentHp) + "/" + std::to_string(maxHp) +
            " | AC " + std::to_string(armorClass);

        characters.push_back(line);
    }

    sqlite3_finalize(stmt);
    return characters;
}
bool GameService::UpdateCharacterLevel(int id, int newLevel)
{
    std::string sql =
        "UPDATE Characters SET level=" + std::to_string(newLevel) +
        " WHERE id=" + std::to_string(id) + ";";

    int result = sqlite3_exec(db->GetConnection(), sql.c_str(), nullptr, nullptr, nullptr);

    if (result == SQLITE_OK)
    {
        if (logger)
            logger->Log("Character level updated. ID = " + std::to_string(id));

        return true;
    }

    return false;
}
bool GameService::DeleteCharacter(int id)
{
    std::string sql =
        "DELETE FROM Characters WHERE id=" + std::to_string(id) + ";";

    int result = sqlite3_exec(db->GetConnection(), sql.c_str(), nullptr, nullptr, nullptr);

    if (result == SQLITE_OK)
    {
        if (logger)
            logger->Log("Character deleted. ID = " + std::to_string(id));

        return true;
    }

    return false;
}
bool GameService::AddItemToCharacter(int characterId, const Item& item)
{
    std::string sql =
        "INSERT INTO Items(characterId, name, type, bonusValue, weight) VALUES("
        + std::to_string(characterId) + ",'"
        + item.GetName() + "','"
        + item.GetType() + "',"
        + std::to_string(item.GetBonusValue()) + ","
        + std::to_string(item.GetWeight()) + ");";

    int result = sqlite3_exec(db->GetConnection(), sql.c_str(), nullptr, nullptr, nullptr);

    if (result == SQLITE_OK)
    {
        if (logger)
            logger->Log("Item added to character ID " + std::to_string(characterId) + ": " + item.GetName());

        return true;
    }

    return false;
}
std::vector<std::string> GameService::GetCharacterItemsJoin()
{
    std::vector<std::string> items;

    const char* sql =
        "SELECT Characters.name, Items.name, Items.type, Items.bonusValue "
        "FROM Characters "
        "JOIN Items ON Characters.id = Items.characterId;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db->GetConnection(), sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        return items;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        std::string characterName = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        std::string itemName = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        std::string itemType = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        int bonus = sqlite3_column_int(stmt, 3);

        std::string line =
            characterName + " -> " + itemName +
            " | Type: " + itemType +
            " | Bonus: " + std::to_string(bonus);

        items.push_back(line);
    }

    sqlite3_finalize(stmt);
    return items;
}