#ifndef LOGGER_H
#define LOGGER_H

#include <QObject>
#include "enums.h"
#include <QFile>

class Logger : public QObject
{
    Q_OBJECT
public:
    static Logger& instance() {
        static Logger i;
        return i;
    }

    // normal log
    void loginf(const QString& msg);
    void logerr(const QString& msg);
    void logwrn(const QString& msg);

    // file system
    void fsinf(const QString& msg);
    void fserr(const QString& msg);
    void fswrn(const QString& msg);

    // todos db
    void dbinf(const QString& msg);
    void dberr(const QString& msg);
    void dbwrn(const QString& msg);
private:
    void log(LogLevel level, LogType type, const QString& msg);

private:
    explicit Logger(QObject* parent = nullptr);
    ~Logger() override;

    QFile m_logFile;

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
};

#endif // LOGGER_H
