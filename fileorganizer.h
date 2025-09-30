#ifndef FILEORGANIZER_H
#define FILEORGANIZER_H

#include <QObject>
#include <QStandardPaths>
#include <QDir>

class FileOrganizer : public QObject
{
    Q_OBJECT
public:
    static FileOrganizer& instance() {
        static FileOrganizer i;
        return i;
    }

    void ensureLogsFolderExists();
    void ensureAppDataFolderExists();
    QString appDataFolderPath() const;

private:
    explicit FileOrganizer(QObject* parent = nullptr) : QObject(parent) {
        ensureAppDataFolderExists();
        ensureLogsFolderExists();
    };

    FileOrganizer(const FileOrganizer&) = delete;
    FileOrganizer& operator=(const FileOrganizer&) = delete;

    ~FileOrganizer() override = default;
};

#endif // FILEORGANIZER_H
