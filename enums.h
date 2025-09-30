#ifndef ENUMS_H
#define ENUMS_H

#include <QString>

// LOG TYPE
enum class LogType {
    LOG, // LOG
    FILE_SYSTEM, // FS
    TODOS // TODOS
};

inline QString logtypetostr(LogType t) {
    switch (t) {
    case LogType::LOG: return "LOG";
    case LogType::FILE_SYSTEM: return "FS";
    case LogType::TODOS: return "TODOS";
    }
    return "";
}

// LOG LEVEL
enum class LogLevel {
    INFO, // INFO
    WARN, // WARN
    ERR // ERROR
};

inline QString loglvltostr(LogLevel t) {
    switch (t) {
    case LogLevel::INFO: return "INFO";
    case LogLevel::WARN: return "WARN";
    case LogLevel::ERR: return "ERROR";
    }
    return "";
}

#endif // ENUMS_H
