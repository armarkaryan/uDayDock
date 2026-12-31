/**
 * @file        main.cpp
 * @brief       Точка входа в программу uDayDock.
 * @details     Данный файл содержит функцию main(), которая:
 *              - Создает экземпляр QApplication;
 *              - Задает имя организации и приложения (от них зависят QSettings и QStandardPaths,
 *                в частности каталог, где лежит settings.set);
 *              - Создает и отображает главное окно приложения
 *              - Запускает цикл обработки событий Qt
 *
 * @author      Артур Маркарян
 * @date        30.12.2026
 * @version     0.1.1.0
 * @license     LGPLv3
 * @copyright   Arthur Markaryan
 *
 * @par Changelog:
 * 30.12.2026   v0.1.1.0    Arthur Markaryan - style: add Doxygen file header.
 * 30.12.2026   v0.1.0.0    Arthur Markaryan - feat: Initial implementation.
 *
 * @see         ...
 */

#include "udaydockwindow.h"

#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <QScreen>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "uDayDock_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            a.installTranslator(&translator);
            break;
        }
    }
    uDayDockWindow w;
#ifdef Q_OS_ANDROID
    w.setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    w.show();
    w.setGeometry(QGuiApplication::primaryScreen()->availableGeometry());
#else
    w.show();
#endif
    return a.exec();
}
