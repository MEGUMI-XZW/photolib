#include <QtTest>

#include <QFile>
#include <QSqlError>
#include <QSqlQuery>
#include <QTemporaryDir>

#include "db/connection.h"
#include "db/migration.h"
#include "db/schema.h"

using namespace photolib::db;

namespace {

bool execSql(QSqlDatabase& db, const QString& sql)
{
    QSqlQuery query(db);
    return query.exec(sql);
}

} // namespace

class TestDatabase : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();

    void migratesFromEmptyToLatest();
    void migrationIsIdempotent();
    void foreignKeysAreEnforced();
    void deletingPhotoCascadesToChildren();
    void duplicatePathIsUpserted();
    void journalModeIsWal();

private:
    QTemporaryDir m_dir;
    QString m_dbPath;
};

void TestDatabase::init()
{
    QVERIFY(m_dir.isValid());
    closeConnection();
    m_dbPath = m_dir.filePath(QStringLiteral("test.db"));
    QFile::remove(m_dbPath);
    QFile::remove(m_dbPath + QStringLiteral("-wal"));
    QFile::remove(m_dbPath + QStringLiteral("-shm"));
}

void TestDatabase::cleanup()
{
    closeConnection();
}

void TestDatabase::migratesFromEmptyToLatest()
{
    QSqlDatabase db = openConnection(m_dbPath);
    QVERIFY2(db.isOpen(), qPrintable(db.lastError().text()));

    QString error;
    QVERIFY2(migrate(db, &error), qPrintable(error));
    QCOMPARE(schemaVersion(db), kSchemaVersion);

    QSqlQuery query(db);
    QVERIFY(query.exec(QStringLiteral(
        "SELECT name FROM sqlite_master WHERE type = 'table' AND name NOT LIKE 'sqlite_%' ORDER BY name")));
    QStringList tables;
    while (query.next())
        tables << query.value(0).toString();
    QCOMPARE(tables, QStringList({"album_photos", "albums", "exif", "photo_tags", "photos", "tags"}));
}

void TestDatabase::migrationIsIdempotent()
{
    QSqlDatabase db = openConnection(m_dbPath);
    QVERIFY(db.isOpen());

    QString error;
    QVERIFY2(migrate(db, &error), qPrintable(error));
    QVERIFY2(migrate(db, &error), qPrintable(error));
    QCOMPARE(schemaVersion(db), kSchemaVersion);
}

void TestDatabase::foreignKeysAreEnforced()
{
    QSqlDatabase db = openConnection(m_dbPath);
    QVERIFY(db.isOpen());
    QVERIFY(migrate(db, nullptr));

    QSqlQuery query(db);
    QVERIFY(query.exec(QStringLiteral("PRAGMA foreign_keys")));
    QVERIFY(query.next());
    QCOMPARE(query.value(0).toInt(), 1);

    QVERIFY(!execSql(db, QStringLiteral(
        "INSERT INTO album_photos(album_id, photo_id) VALUES (1, 1)")));
}

void TestDatabase::deletingPhotoCascadesToChildren()
{
    QSqlDatabase db = openConnection(m_dbPath);
    QVERIFY(db.isOpen());
    QVERIFY(migrate(db, nullptr));

    QVERIFY(execSql(db, QStringLiteral(
        "INSERT INTO photos(path, file_size, mtime) VALUES ('a.jpg', 100, 1)")));
    QVERIFY(execSql(db, QStringLiteral("INSERT INTO exif(photo_id, iso) VALUES (1, 100)")));
    QVERIFY(execSql(db, QStringLiteral("INSERT INTO tags(name) VALUES ('trip')")));
    QVERIFY(execSql(db, QStringLiteral("INSERT INTO photo_tags(photo_id, tag_id) VALUES (1, 1)")));

    QVERIFY(execSql(db, QStringLiteral("DELETE FROM photos WHERE id = 1")));

    QSqlQuery query(db);
    QVERIFY(query.exec(QStringLiteral("SELECT COUNT(*) FROM exif")));
    QVERIFY(query.next());
    QCOMPARE(query.value(0).toInt(), 0);

    QVERIFY(query.exec(QStringLiteral("SELECT COUNT(*) FROM photo_tags")));
    QVERIFY(query.next());
    QCOMPARE(query.value(0).toInt(), 0);

    QVERIFY(query.exec(QStringLiteral("SELECT COUNT(*) FROM tags")));
    QVERIFY(query.next());
    QCOMPARE(query.value(0).toInt(), 1);
}

void TestDatabase::duplicatePathIsUpserted()
{
    QSqlDatabase db = openConnection(m_dbPath);
    QVERIFY(db.isOpen());
    QVERIFY(migrate(db, nullptr));

    QVERIFY(execSql(db, QStringLiteral(
        "INSERT INTO photos(path, file_size, mtime) VALUES ('a.jpg', 100, 1)")));
    QVERIFY(execSql(db, QStringLiteral(
        "INSERT INTO photos(path, file_size, mtime) VALUES ('a.jpg', 200, 2) "
        "ON CONFLICT(path) DO UPDATE SET file_size = excluded.file_size, mtime = excluded.mtime")));

    QSqlQuery query(db);
    QVERIFY(query.exec(QStringLiteral("SELECT COUNT(*), MAX(file_size), MAX(mtime) FROM photos")));
    QVERIFY(query.next());
    QCOMPARE(query.value(0).toInt(), 1);
    QCOMPARE(query.value(1).toInt(), 200);
    QCOMPARE(query.value(2).toInt(), 2);
}

void TestDatabase::journalModeIsWal()
{
    QSqlDatabase db = openConnection(m_dbPath);
    QVERIFY(db.isOpen());

    QSqlQuery query(db);
    QVERIFY(query.exec(QStringLiteral("PRAGMA journal_mode")));
    QVERIFY(query.next());
    QCOMPARE(query.value(0).toString().toLower(), QStringLiteral("wal"));
}

QTEST_GUILESS_MAIN(TestDatabase)
#include "tst_database.moc"
