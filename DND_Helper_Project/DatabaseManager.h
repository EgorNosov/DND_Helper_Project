#pragma once
#include <winsqlite/winsqlite3.h>
#include <string>

class DatabaseManager
{
private:
    sqlite3* db;
    std::string dbPath;

public:
    DatabaseManager(const std::string& dbPath);
    ~DatabaseManager();

    bool Open();
    void Close();

    sqlite3* GetConnection();

    void CreateTables();
    bool Execute(const std::string& sql);
};