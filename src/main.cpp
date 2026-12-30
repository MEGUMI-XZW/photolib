#include "db/connection.h"
#include "db/migration.h"
#include "db/schema.h"
#include "ui/mainwindow.h"

#include <QApplication>
#include <QDir>
#include <QSqlError>
#include <QStandardPaths>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    QCoreApplication::setOrganizationName(QStringLiteral("photolib"));
    QCoreApplication::setApplicationName(QStringLiteral("photolib"));

    const QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dataDir);
    const QString dbPath = dataDir + QStringLiteral("/photo.db");

    QString status;
    {
        QSqlDatabase db = photolib::db::openConnection(dbPath);
        if (!db.isOpen()) {
            status = QStringLiteral("数据库打开失败: ") + db.lastError().text();
        } else {
            QString error;
            if (!photolib::db::migrate(db, &error))
                status = QStringLiteral("数据库迁移失败: ") + error;
            else
                status = QStringLiteral("数据库就绪: %1 (schema v%2)")
                             .arg(dbPath)
                             .arg(photolib::db::kSchemaVersion);
        }
    }

    MainWindow window;
    window.setStatusMessage(status);
    window.show();

    const int exitCode = app.exec();
    photolib::db::closeConnection();
    return exitCode;
}
