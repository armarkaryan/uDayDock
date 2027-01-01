/**
 * @file        uanalogclock.h
 * @brief       Модуль виджета аналоговых часов (заголовочный файл).
 * @details     Содержит объявления класса uAnalogClock — виджета аналоговых
 *              часов с часовой, минутной и секундной стрелками. История
 *              изменений модуля ведётся в этом файле.
 *
 * @author      Артур Маркарян
 * @date        01.01.2027
 * @version     0.1.2.2
 * @license		LGPLv3
 * @copyright   Arthur Markaryan
 *
 * @par Changelog:

 * 01.01.2027   v0.1.2.2    Arthur Markaryan - license: switch module to LGPLv3; docs: update license metadata.
 * 01.01.2027   v0.1.2.1    Arthur Markaryan - docs: add Doxygen comments, update license metadata;
 *                          style: use tabs and non-reserved include guard, synchronize cpp metadata.
 * 31.12.2026   v0.1.2.0    Arthur Markaryan - refactor: remove keyPressEvent from widget.
 * 31.12.2026   v0.1.1.0    Arthur Markaryan - feat: implement analog clock functionality from AnalogClock.
 * 30.12.2026   v0.1.0.0    Arthur Markaryan - feat: Initial implementation.
 *
 * @see         uAnalogClock
 */

#ifndef _UANALOGCLOCK_H_
#define _UANALOGCLOCK_H_

#include <QWidget>

/* Module version ------------------------------------------------------------*/

//! uAnalogClock module version number (версия виджета аналоговых часов).
#define UANALOGCLOCK_NAME			"uAnalogClock"
#define UANALOGCLOCK_VERSION_MAIN	(0x00U)	/*!< [31:24] main version */
#define UANALOGCLOCK_VERSION_SUB1	(0x01U)	/*!< [23:16] sub1 version */
#define UANALOGCLOCK_VERSION_SUB2	(0x02U)	/*!< [15:8]  sub2 version */
#define UANALOGCLOCK_VERSION_RC		(0x02U)	/*!< [7:0]   release candidate */
#define UANALOGCLOCK_VERSION		((UANALOGCLOCK_VERSION_MAIN << 24) \
									|(UANALOGCLOCK_VERSION_SUB1 << 16) \
									|(UANALOGCLOCK_VERSION_SUB2 << 8 ) \
									|(UANALOGCLOCK_VERSION_RC))

QT_BEGIN_NAMESPACE
namespace Ui {
class uAnalogClock;
}
QT_END_NAMESPACE

/**
* @class uAnalogClock
* @brief Виджет аналоговых часов.
* @details Отрисовывает циферблат с часовой, минутной и секундной стрелками.
*          Цвета стрелок берутся из палитры виджета, а показания обновляются
*          раз в секунду по сигналу внутреннего QTimer.
*/
class uAnalogClock : public QWidget
{
	Q_OBJECT

public:
	/**
	* @brief Создаёт виджет аналоговых часов.
	* @param parent Родительский виджет; nullptr — виджет без родителя.
	*/
	explicit uAnalogClock(QWidget *parent = nullptr);

	/**
	* @brief Разрушает виджет и освобождает сгенерированную форму.
	*/
	~uAnalogClock();

protected:
	/**
	* @brief Отрисовывает циферблат и стрелки текущего времени.
	* @param event Событие перерисовки; параметр не используется.
	*/
	void paintEvent(QPaintEvent *event) override;

private:
	Ui::uAnalogClock *ui;	//!< Указатель на сгенерированную форму.
};

#endif // _UANALOGCLOCK_H_
