#include "fileorganizer.h"
#include "consts.h"
#include "logger.h"

#include <QFile>

QString FileOrganizer::appDataFolderPath() const {
    QString roaming = qEnvironmentVariable("APPDATA");
    if (roaming.isEmpty()) {
        roaming = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    }
    return QDir(roaming).filePath(APP_NAME);
}

void FileOrganizer::ensureAppDataFolderExists() {
    QDir dir(appDataFolderPath());

    // create Notee appdata folder
    if (!dir.exists()) {
        Logger::instance().fswrn("Notee AppData directory not exists, creating...");
        if (!dir.mkpath(".")) {
            Logger::instance().fserr("Cannot create appdata directory: " + dir.absolutePath());
        }
    }
}

void FileOrganizer::ensureLogsFolderExists() {
    QDir dir(appDataFolderPath() + "/logs");

    // create logs folder
    if (!dir.exists()) {
        Logger::instance().fswrn("Logs folder cannot be found, creating...");
        if (!dir.mkpath(".")) {
            Logger::instance().fserr("Cannot create logs folder: " + dir.absolutePath());
        }
    }
}
