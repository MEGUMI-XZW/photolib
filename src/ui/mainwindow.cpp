#include "ui/mainwindow.h"

#include <QLabel>
#include <QStatusBar>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("photolib"));
    resize(1100, 720);

    auto* placeholder = new QLabel(QStringLiteral("照片库为空：下一步在这里显示时间轴网格"), this);
    placeholder->setAlignment(Qt::AlignCenter);
    placeholder->setStyleSheet(QStringLiteral("color: #888888; font-size: 14px;"));
    setCentralWidget(placeholder);

    statusBar()->showMessage(QStringLiteral("就绪"));
}

void MainWindow::setStatusMessage(const QString& text)
{
    statusBar()->showMessage(text);
}
