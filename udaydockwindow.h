/**
 * @file        udaydockwindow.h
 * @brief       Модуль главного окна приложения uDayDock (заголовочный файл).
 * @details     Содержит объявления класса uDayDockWindow — главного окна
 *              с аналоговыми часами, календарём и редактором сводки дня.
 *              История изменений модуля ведётся в этом файле.
 *
 * @author      Артур Маркарян
 * @date		01.01.2027
 * @version		0.1.2.0
 * @license		LGPLv3
 * @copyright	Arthur Markaryan
 *
 * @par Changelog:
 * 01.01.2027   v0.1.2.0    Arthur Markaryan - feat: bind the calendar selection to uDaySummary and switch
 *                          the main layout to vertical on narrow screens for Android tablets;
 *                          license: switch module to LGPLv3.
 * 01.01.2027   v0.1.1.2    Arthur Markaryan - fix: correct UDAY_DOCK_WINDOW_VERSION expansion and make constructor explicit;
 *                          docs: add Doxygen comments, update license metadata and remove inaccurate version output claim;
 *                          style: use tabs and non-reserved include guard, synchronize cpp metadata.
 * 31.12.2026   v0.1.1.1    Arthur Markaryan - feat: add Analog Clock widget to the main window.
 * 30.12.2026   v0.1.1.0    Arthur Markaryan - style: add Doxygen file header.
 * 30.12.2026   v0.1.0.0    Arthur Markaryan - feat: Initial implementation.
 *
 * @see         uDayDockWindow, uAnalogClock, uDaySummary
 */

#ifndef _UDAYDOCKWINDOW_H_
#define _UDAYDOCKWINDOW_H_

#include <QMainWindow>

/* Module version ------------------------------------------------------------*/

//! uDayDockWindow module version number (версия главного окна приложения).
#define UDAY_DOCK_WINDOW_NAME				"uDayDockWindow"
#define UDAY_DOCK_WINDOW_VERSION_MAIN		(0x00U)	/*!< [31:24] main version */
#define UDAY_DOCK_WINDOW_VERSION_SUB1		(0x01U)	/*!< [23:16] sub1 version */
#define UDAY_DOCK_WINDOW_VERSION_SUB2		(0x02U)	/*!< [15:8]  sub2 version */
#define UDAY_DOCK_WINDOW_VERSION_RC			(0x00U)	/*!< [7:0]   release candidate */
#define UDAY_DOCK_WINDOW_VERSION			((UDAY_DOCK_WINDOW_VERSION_MAIN << 24) \
											|(UDAY_DOCK_WINDOW_VERSION_SUB1 << 16) \
											|(UDAY_DOCK_WINDOW_VERSION_SUB2 << 8 ) \
											|(UDAY_DOCK_WINDOW_VERSION_RC))

QT_BEGIN_NAMESPACE
namespace Ui {
class uDayDockWindow;
}
QT_END_NAMESPACE

/**
 * @class uDayDockWindow
 * @brief Главное окно приложения uDayDock.
 * @details Содержит форму с виджетами аналоговых часов uAnalogClock,
 *          календаря QCalendarWidget и редактора сводки дня uDaySummary.
 *          Выбор даты в календаре передаётся в uDaySummary. На узких экранах
 *          блок часов и календаря располагается над сводкой дня, на широких —
 *          слева от неё. Компоновка и дочерние виджеты описаны в
 *          udaydockwindow.ui.
 */
class uDayDockWindow : public QMainWindow
{
	Q_OBJECT

public:
	/**
	 * @brief Создаёт главное окно, инициализирует форму и связывает календарь со сводкой дня.
	 * @param parent Родительский виджет; nullptr — окно без родителя.
	 */
	explicit uDayDockWindow(QWidget *parent = nullptr);

	/**
	 * @brief Разрушает главное окно и освобождает сгенерированную форму.
	 */
	~uDayDockWindow();

protected:
	/**
	 * @brief Переключает ориентацию основной компоновки по ширине окна.
	 * @param event Событие изменения размера окна.
	 * @details При ширине меньше 900 пикселей блоки часов и календаря
	 *          располагаются над сводкой дня, иначе — слева от неё.
	 */
	void resizeEvent(QResizeEvent *event) override;

private:
	//! Применяет горизонтальную или вертикальную компоновку по текущей ширине окна.
	void updateLayoutDirection();

	Ui::uDayDockWindow *ui;	//!< Указатель на сгенерированную форму.
};

#endif // _UDAYDOCKWINDOW_H_
