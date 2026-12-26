#include <QApplication>
#include <QPushButton>
#include <QComboBox>
#include <QAbstractItemView>
#include <QDir>
#include <QFile>
#include <QFrame>
#include "LoginWindow.h"
#include "MainWindow.h"
#include "StyleHelper.h"
#include "class.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    app.setApplicationName("JobMatch");
    app.setApplicationDisplayName("JobMatch — Quản lý việc làm");
    app.setOrganizationName("DUT_PBL2");

    QStringList searchDirs = {
        QDir::currentPath(),
        app.applicationDirPath(),
        QDir(app.applicationDirPath()).filePath(".."),
        QDir(app.applicationDirPath()).filePath("../.."),
        QDir(app.applicationDirPath()).filePath("../../..")
    };

    for (const QString &dirPath : searchDirs) {
        if (QFile::exists(QDir(dirPath).filePath("users.txt"))) {
            QDir::setCurrent(dirPath);
            break;
        }
    }

    app.setStyleSheet(StyleHelper::getStyleSheet());

    Data dt;

    LoginWindow loginWindow(dt);
    MainWindow mainWindow(dt);

    QObject::connect(&loginWindow, &LoginWindow::loginSuccess,
                     [&loginWindow, &mainWindow](int userId, const QString &email, const QString &role) {
        mainWindow.setSession(userId, email, role);
        mainWindow.showMaximized();
        loginWindow.hide();
    });

    QObject::connect(&mainWindow, &MainWindow::logoutRequested,
                     [&loginWindow, &mainWindow]() {
        mainWindow.hide();
        loginWindow.show();
    });

    loginWindow.show();

    return app.exec();
}
