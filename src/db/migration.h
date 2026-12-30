#pragma once

#include <QSqlDatabase>
#include <QString>

namespace photolib::db {

// 读取 PRAGMA user_version；读取失败返回 -1。
int schemaVersion(QSqlDatabase& db);

// 把数据库升级到 kSchemaVersion。幂等：已是最新时直接返回 true。
// 迁移在单个事务内完成，任何一步失败都会回滚；errorMessage 非空时写入失败原因。
bool migrate(QSqlDatabase& db, QString* errorMessage = nullptr);

} // namespace photolib::db
