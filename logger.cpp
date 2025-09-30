#include "logger.h"
#include <QDateTime>
#include "enums.h"
#include <QDir>
#include "fileorganizer.h"

Logger::Logger(QObject* parent)
    : QObject(parent)
{
    // AppData/logs klasörü yolu
    QString logsDirPath = FileOrganizer::instance().appDataFolderPath() + "/logs";

    // Klasör yoksa oluştur
    QDir dir;
    if (!dir.exists(logsDirPath)) {
        if (!dir.mkpath(logsDirPath)) {
            qWarning() << "[LOG/WARN] Can't create logs folder: " << logsDirPath;
            return;
        }
    }

    // Dosya adı
    QString fileName = QDateTime::currentDateTime().toString("dd.MM.yyyy-hh.mm.ss") + ".log";
    QString filePath = logsDirPath + "/" + fileName;

    m_logFile.setFileName(filePath);

    if (!m_logFile.open(QIODevice::Append | QIODevice::Text)) {
        qWarning() << "[LOG/WARN] Can't open log file: " << filePath;
    }
}

Logger::~Logger() {
    if (m_logFile.isOpen())
        m_logFile.close();
}

// normal log
void Logger::loginf(const QString& msg) {
    log(LogLevel::INFO, LogType::LOG, msg);
}

void Logger::logerr(const QString& msg) {
    log(LogLevel::ERR, LogType::LOG, msg);
}

void Logger::logwrn(const QString& msg) {
    log(LogLevel::WARN, LogType::LOG, msg);
}

// file system
void Logger::fsinf(const QString& msg) {
    log(LogLevel::INFO, LogType::FILE_SYSTEM, msg);
}

void Logger::fserr(const QString& msg) {
    log(LogLevel::ERR, LogType::FILE_SYSTEM, msg);
}

void Logger::fswrn(const QString& msg) {
    log(LogLevel::WARN, LogType::FILE_SYSTEM, msg);
}

// todos db
void Logger::dbinf(const QString& msg) {
    log(LogLevel::INFO, LogType::TODOS, msg);
}

void Logger::dberr(const QString& msg) {
    log(LogLevel::ERR, LogType::TODOS, msg);
}

void Logger::dbwrn(const QString& msg) {
    log(LogLevel::WARN, LogType::TODOS, msg);
}

void Logger::log(LogLevel level, LogType type, const QString& msg) {
    // Date [TYPE/INFO] msg
    QString timeStamp = QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss");
    QString l = QString("[%1/%2]").arg(loglvltostr(level), logtypetostr(type));

    QString logLine = QString("%1 %2 %3").arg(timeStamp, l, msg);

    qDebug() << logLine;

    if (m_logFile.isOpen()) {
        QTextStream out(&m_logFile);
        out << logLine << "\n";
        out.flush();
    }
}
