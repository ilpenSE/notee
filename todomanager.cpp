#include "todomanager.h"
#include "logger.h"
#include "fileorganizer.h"

#include <QDir>

QString TodoManager::dbPath() const {
    // db yolu: AppData/Roaming/Notee/todos.sqlite
    return FileOrganizer::instance().appDataFolderPath() + "/todos.sqlite";
}

bool TodoManager::connectdb() {
    // connect database
    if (db.isValid() && db.isOpen()) return true;

    const QString path = dbPath();
    db = QSqlDatabase::addDatabase("QSQLITE", "macros_conn");
    db.setDatabaseName(path);
    if (!db.open()) return false;

    return true;
}
