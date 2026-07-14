#pragma once

#include <mutex>
#include <string>

using namespace std;

enum class LogLevel
{
    INFO,
    WARNING,
    ERROR,
    NONE
};

class Logger
{
public:

    static void setLevel(LogLevel level);

    static void info(const string& message);

    static void warning(const string& message);

    static void error(const string& message);

private:

    static void print(
        LogLevel level,
        const string& prefix,
        const string& message);

private:

    static mutex mutex_;

    static LogLevel currentLevel_;
};