#pragma once

#include<string>

namespace fastlog
{
    enum LEVEL
    {
        FATAL,
        ERROR,
        WARNNING,
        INFO,
        DEBUG
    };
    const char * LevelToString(LEVEL level)
    {
        switch (level)
        {
        case FATAL:
            return "FATAL";
        case ERROR:
            return "ERROR";
        case WARNNING:
            return "WARNNING";
        case INFO:
            return "INFO";
        case DEBUG:
            return "DEBUG";
        default:
            return "UNKNOW";
        }
    }

}