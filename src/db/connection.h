#pragma once

#include <QSqlDatabase>
#include <QString>

namespace photolib::db {

// 为当前线程打开（或复用）一个独立的 SQLite 连接，并设置连接级 PRAGMA：
// WAL、foreign_keys=ON、busy_timeout=5000、synchronous=NORMAL。
// 注意：QSqlDatabase 不能跨线程共享，每个线程都必须调用本函数获取自己的连接。
// 返回的连接若 isOpen() 为 false，可通过 lastError() 查看原因。
QSqlDatabase openConnection(const QString& databasePath);

// 关闭并移除当前线程的连接。线程退出前调用，避免 Qt 的连接泄漏警告。
void closeConnection();

} // namespace photolib::db
