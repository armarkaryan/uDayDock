/**
 * @file        main.cpp
 * @brief       Точка входа в программу uDayDock.
 * @details     Создаёт экземпляр QApplication, пытается загрузить перевод
 *              для языка интерфейса из ресурса :/i18n, создаёт и показывает
 *              главное окно, после чего запускает цикл обработки событий Qt.
 *              На Android окно показывается без рамки на всю доступную
 *              область основного экрана.
 *
 * @author      Артур Маркарян
 * @date        01.01.2027 
 * @version     0.1.1.1
 * @license		LGPLv3
 * @copyright   Arthur Markaryan
 *
 * @see         main.h, uDayDockWindow
 */

#include "main.h"
#include "udaydockwindow.h"

#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <QScreen>

/**
* @brief Точка входа в программу uDayDock.
* @param argc Количество аргументов командной строки.
* @param argv Массив аргументов командной строки.
* @return Код завершения, возвращённый циклом обработки событий Qt.
*/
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
