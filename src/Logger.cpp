#include "../include/Logger.h"

#include <iostream>

using namespace std;

mutex Logger::mutex_;

LogLevel Logger::currentLevel_ =
    LogLevel::INFO;

void Logger::setLevel(
    LogLevel level)
{
    currentLevel_ = level;
}

void Logger::info(
    const string& message)
{
    print(
        LogLevel::INFO,
        "[INFO] ",
        message);
}

void Logger::warning(
    const string& message)
{
    print(
        LogLevel::WARNING,
        "[WARNING] ",
        message);
}

void Logger::error(
    const string& message)
{
    print(
        LogLevel::ERROR,
        "[ERROR] ",
        message);
}

void Logger::print(
    LogLevel level,
    const string& prefix,
    const string& message)
{
    if (currentLevel_ == LogLevel::NONE)
    {
        return;
    }

    if (static_cast<int>(level) <
        static_cast<int>(currentLevel_))
    {
        return;
    }

    lock_guard<mutex> lock(mutex_);

    cout
        << prefix
        << message
        << endl;
}