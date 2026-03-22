#include "MainForm.h"
#include "DatabaseManager.h"
#include "FileLogger.h"
#include "GameService.h"
#include <ctime>
#include <cstdlib>

using namespace System;
using namespace System::Windows::Forms;
using namespace DND_Helper_Project;

[STAThreadAttribute]
int main(array<String^>^ args)
{
    std::srand((unsigned)std::time(0));

    DatabaseManager* db = new DatabaseManager("dnd_helper.db");
    db->Open();
    db->CreateTables();

    ILogger* logger = new FileLogger("logs.txt");
    GameService* service = new GameService(db, logger);

    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    Application::Run(gcnew MainForm(service));

    delete service;
    delete logger;
    delete db;

    return 0;
}