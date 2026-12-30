#include "db/migration.h"

#include "db/schema.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QStringList>

namespace photolib::db {
namespace {

bool execScript(QSqlDatabase& db, const char* script, QString* errorMessage)
{
    const QStringList statements =
        QString::fromUtf8(script).split(QLatin1Char(';'), Qt::SkipEmptyParts);
    for (const QString& raw : statements) {
        const QString sql = raw.trimmed();
        if (sql.isEmpty())
            continue;
        QSqlQuery query(db);
        if (!query.exec(sql)) {
            if (errorMessage) {
                *errorMessage = query.lastError().text() + QStringLiteral(" [SQL: ")
                                + sql + QLatin1Char(']');
            }
            return false;
        }
    }
    return true;
}

bool applyV1(QSqlDatabase& db, QString* errorMessage)
{
    return execScript(db, kSchemaV1Sql, errorMessage);
}

} // namespace

int schemaVersion(QSqlDatabase& db)
{
    QSqlQuery query(db);
    if (!query.exec(QStringLiteral("PRAGMA user_version")) || !query.next())
        return -1;
    return query.value(0).toInt();
}

bool migrate(QSqlDatabase& db, QString* errorMessage)
{
    const int current = schemaVersion(db);
    if (current < 0) {
        if (errorMessage)
            *errorMessage = QStringLiteral("failed to read PRAGMA user_version");
        return false;
    }
    if (current >= kSchemaVersion)
        return true;

    if (!db.transaction()) {
        if (errorMessage)
            *errorMessage = db.lastError().text();
        return false;
    }

    bool ok = true;
    if (current < 1)
        ok = applyV1(db, errorMessage);

    if (ok) {
        QSqlQuery bump(db);
        ok = bump.exec(QStringLiteral("PRAGMA user_version = %1").arg(kSchemaVersion));
        if (!ok && errorMessage)
            *errorMessage = bump.lastError().text();
    }

    if (!ok) {
        db.rollback();
        return false;
    }

    if (!db.commit()) {
        if (errorMessage)
            *errorMessage = db.lastError().text();
        db.rollback();
        return false;
    }
    return true;
}

} // namespace photolib::db
