#include "FileLogger.h"
#include <fstream>
#include <ctime>

FileLogger::FileLogger(const std::string& filePath)
    : filePath(filePath)
{
}

FileLogger::~FileLogger()
{
}

void FileLogger::Log(const std::string& message)
{
    std::ofstream file(filePath, std::ios::app);

    if (!file.is_open())
        return;

    time_t now = time(0);
    tm localTime;
    localtime_s(&localTime, &now);

    char buffer[50];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &localTime);

    file << "[" << buffer << "] " << message << std::endl;
}