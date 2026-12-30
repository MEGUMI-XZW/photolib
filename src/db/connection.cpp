#include "db/connection.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QThread>

namespace photolib::db {
namespace {

QString connectionNameForCurrentThread()
{
    return QStringLiteral("photolib-%1")
        .arg(reinterpret_cast<qulonglong>(QThread::currentThread()));
}

} // namespace

QSqlDatabase openConnection(const QString& databasePath)
{
    const QString name = connectionNameForCurrentThread();
    QSqlDatabase db = QSqlDatabase::contains(name)
                          ? QSqlDatabase::database(name)
                          : QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), name);

    if (db.isOpen())
        return db;

    db.setDatabaseName(databasePath);
    if (!db.open())
        return db;

    QSqlQuery pragma(db);
    pragma.exec(QStringLiteral("PRAGMA journal_mode=WAL"));
    pragma.exec(QStringLiteral("PRAGMA foreign_keys=ON"));
    pragma.exec(QStringLiteral("PRAGMA busy_timeout=5000"));
    pragma.exec(QStringLiteral("PRAGMA synchronous=NORMAL"));
    return db;
}

void closeConnection()
{
    const QString name = connectionNameForCurrentThread();
    if (!QSqlDatabase::contains(name))
        return;

    {
        QSqlDatabase db = QSqlDatabase::database(name, false);
        if (db.isOpen())
            db.close();
    }
    QSqlDatabase::removeDatabase(name);
}

} // namespace photolib::db
