#ifndef TODOMANAGER_H
#define TODOMANAGER_H

#include "logger.h"

#include <QObject>
#include <QSql>
#include <QSqlDatabase>

class TodoManager : public QObject {
    Q_OBJECT
public:
    static TodoManager& instance() {
        static TodoManager ins;
        return ins;
    }

    QString dbPath() const;
    bool connectdb();

private:
    explicit TodoManager(QObject *parent = nullptr) : QObject(parent) {
        if (!connectdb()) {
            Logger::instance().dberr("Cannot connect to database: " + dbPath());
            return;
        }
    };

    TodoManager(const TodoManager&) = delete;
    TodoManager& operator=(const TodoManager&) = delete;

    ~TodoManager() override = default;

    QSqlDatabase db;
};

#endif // TODOMANAGER_H
