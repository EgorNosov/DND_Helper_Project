#pragma once
#include "ILogger.h"
#include <string>

class FileLogger : public ILogger
{
private:
    std::string filePath;

public:
    FileLogger(const std::string& filePath = "logs.txt");
    ~FileLogger() override;

    void Log(const std::string& message) override;
};