#include "DatabaseManager.h"
#include <iostream>

DatabaseManager::DatabaseManager(const std::string& dbPath)
    : db(nullptr), dbPath(dbPath)
{
}

DatabaseManager::~DatabaseManager()
{
    Close();
}

bool DatabaseManager::Open()
{
    if (sqlite3_open(dbPath.c_str(), &db) == SQLITE_OK)
    {
        std::cout << "Database opened successfully.\n";
        return true;
    }

    std::cout << "Failed to open database.\n";
    return false;
}

void DatabaseManager::Close()
{
    if (db != nullptr)
    {
        sqlite3_close(db);
        db = nullptr;
    }
}

sqlite3* DatabaseManager::GetConnection()
{
    return db;
}

bool DatabaseManager::Execute(const std::string& sql)
{
    char* errMsg = nullptr;

    if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg) == SQLITE_OK)
    {
        return true;
    }
    else
    {
        std::cout << "SQL error: ";
        if (errMsg != nullptr)
        {
            std::cout << errMsg << std::endl;
            sqlite3_free(errMsg);
        }
        else
        {
            std::cout << "unknown error\n";
        }

        return false;
    }
}

void DatabaseManager::CreateTables()
{
    std::string createCharacters =
        "CREATE TABLE IF NOT EXISTS Characters ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "name TEXT,"
        "classType TEXT,"
        "level INTEGER,"
        "maxHp INTEGER,"
        "currentHp INTEGER,"
        "armorClass INTEGER);";

    std::string createItems =
        "CREATE TABLE IF NOT EXISTS Items ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "characterId INTEGER,"
        "name TEXT,"
        "type TEXT,"
        "bonusValue INTEGER,"
        "weight REAL);";

    std::string createDiceRolls =
        "CREATE TABLE IF NOT EXISTS DiceRolls ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "expression TEXT,"
        "result INTEGER);";

    if (Execute(createCharacters))
        std::cout << "Characters table created.\n";
    else
        std::cout << "Error creating Characters table.\n";

    if (Execute(createItems))
        std::cout << "Items table created.\n";
    else
        std::cout << "Error creating Items table.\n";

    if (Execute(createDiceRolls))
        std::cout << "DiceRolls table created.\n";
    else
        std::cout << "Error creating DiceRolls table.\n";
}