/**
 * @file        udaydockwindow.h
 * @brief       Модуль главного окна приложения uDayDock (заголовочный файл).
 * @details     Содержит определения типов, структур и функций для работы GUI.
 *
 * @author      Артур Маркарян
 * @date        31.12.2026
 * @version     0.1.1.1
 * @license     LGPLv3
 * @copyright   Arthur Markaryan
 *
 * @par Changelog:
 * 31.12.2026   v0.1.1.1    Arthur Markaryan - feat: add Analog Clock widget to the main window.
 * 30.12.2026   v0.1.1.0    Arthur Markaryan - style: add Doxygen file header.
 * 30.12.2026   v0.1.0.0    Arthur Markaryan - feat: Initial implementation.
 *
 * @see         uDayDockWindow
 */

#ifndef _UDAYDOCKWINDOW_H_
#define _UDAYDOCKWINDOW_H_

#include <QMainWindow>

/* Module version ------------------------------------------------------------*/

//! uDayDockWindow module version number (версия главного окна приложения).
//! Значения должны совпадать с project(... VERSION ...) в CMakeLists.txt:
//! отсюда их берёт заголовок окна и печатает четырьмя составляющими.
#define UDAY_DOCK_WINDOW_NAME               "uDayDockWindow"
#define UDAY_DOCK_WINDOW_VERSION_MAIN       (0x00U) /*!< [31:24] main version */
#define UDAY_DOCK_WINDOW_VERSION_SUB1       (0x01U) /*!< [23:16] sub1 version */
#define UDAY_DOCK_WINDOW_VERSION_SUB2       (0x01U) /*!< [15:8]  sub2 version */
#define UDAY_DOCK_WINDOW_VERSION_RC         (0x01U) /*!< [7:0]  release candidate */
#define UDAY_DOCK_WINDOW_VERSION            ((UDAY_DOCK_VERSION_MAIN << 24) \
                                            |UDAY_DOCK_VERSION_SUB1 << 16) \
                                            |(UDAY_DOCK_VERSION_SUB2 << 8 ) \
                                            |(UDAY_DOCK_VERSION_RC))

QT_BEGIN_NAMESPACE
namespace Ui {
class uDayDockWindow;
}
QT_END_NAMESPACE

class uDayDockWindow : public QMainWindow
{
    Q_OBJECT

public:
    uDayDockWindow(QWidget *parent = nullptr);
    ~uDayDockWindow();

private:
    Ui::uDayDockWindow *ui;
};
#endif // _UDAYDOCKWINDOW_H_
