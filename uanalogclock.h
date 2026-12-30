/**
 * @file        uanalogclock.h
 * @brief       Модуль виджета аналоговых часов (заголовочный файл).
 * @details     Содержит определения класса uAnalogClock, реализующего
 *              аналоговые часы с отображением часовой, минутной и секундной
 *              стрелок.
 *
 * @author      Артур Маркарян
 * @date        31.12.2026
 * @version     0.1.1.0
 * @license     LGPLv3
 * @copyright   Arthur Markaryan
 *
 * @par Changelog:
 * 31.12.2026   v0.1.1.0    Arthur Markaryan - feat: implement analog clock
 *                                               functionality from AnalogClock.
 * 30.12.2026   v0.1.0.0    Arthur Markaryan - feat: Initial implementation.
 *
 * @see         uAnalogClock
 */

#ifndef _UANALOGCLOCK_H_
#define _UANALOGCLOCK_H_

#include <QWidget>

/* Module version ------------------------------------------------------------*/

//! uAnalogClock module version number (версия виджета аналоговых часов).
#define UANALOGCLOCK_NAME                   "uAnalogClock"
#define UANALOGCLOCK_VERSION_MAIN           (0x00U) /*!< [31:24] main version */
#define UANALOGCLOCK_VERSION_SUB1           (0x01U) /*!< [23:16] sub1 version */
#define UANALOGCLOCK_VERSION_SUB2           (0x01U) /*!< [15:8]  sub2 version */
#define UANALOGCLOCK_VERSION_RC             (0x00U) /*!< [7:0]  release candidate */
#define UANALOGCLOCK_VERSION                ((UANALOGCLOCK_VERSION_MAIN << 24) \
                                            |(UANALOGCLOCK_VERSION_SUB1 << 16) \
                                            |(UANALOGCLOCK_VERSION_SUB2 << 8 ) \
                                            |(UANALOGCLOCK_VERSION_RC))

QT_BEGIN_NAMESPACE
namespace Ui {
class uAnalogClock;
}
QT_END_NAMESPACE

class uAnalogClock : public QWidget
{
    Q_OBJECT

public:
    explicit uAnalogClock(QWidget *parent = nullptr);
    ~uAnalogClock();

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    Ui::uAnalogClock *ui;
};

#endif // _UANALOGCLOCK_H_
