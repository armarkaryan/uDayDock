/**
 * @file		udaysummary.h
 * @brief		Модуль виджета сводки дня (заголовочный файл).
 * @details		Содержит объявления класса uDaySummary — виджета-заготовки
 *				сводки дня. Сейчас виджет показывает только статическую метку
 *				из udaysummary.ui; данные дня ещё не обрабатываются. История
 *				изменений модуля ведётся в этом файле.
 *
 * @author		Артур Маркарян
 * @date		01.01.2027
 * @version		0.1.0.1
 * @license		GPLv3
 * @copyright	Arthur Markaryan
 *
 * @par Changelog:
 * 01.01.2027	v0.1.0.1	Arthur Markaryan - feat: add module version constants;
 *							docs: describe the placeholder widget accurately, add Doxygen comments;
 *							style: use tabs.
 * 30.12.2026	v0.1.0.0	Arthur Markaryan - feat: Initial implementation.
 *
 * @see         uDaySummary
 */

#ifndef _UDAYSUMMARY_H_
#define _UDAYSUMMARY_H_

#include <QWidget>

/* Module version ------------------------------------------------------------*/

//! uDaySummary module version number (версия виджета сводки дня).
#define UDAY_SUMMARY_NAME			"uDaySummary"
#define UDAY_SUMMARY_VERSION_MAIN	(0x00U)	/*!< [31:24] main version */
#define UDAY_SUMMARY_VERSION_SUB1	(0x01U)	/*!< [23:16] sub1 version */
#define UDAY_SUMMARY_VERSION_SUB2	(0x00U)	/*!< [15:8]  sub2 version */
#define UDAY_SUMMARY_VERSION_RC		(0x01U)	/*!< [7:0]   release candidate */
#define UDAY_SUMMARY_VERSION		((UDAY_SUMMARY_VERSION_MAIN << 24) \
									|(UDAY_SUMMARY_VERSION_SUB1 << 16) \
									|(UDAY_SUMMARY_VERSION_SUB2 << 8 ) \
									|(UDAY_SUMMARY_VERSION_RC))

QT_BEGIN_NAMESPACE
namespace Ui {
class uDaySummary;
}
QT_END_NAMESPACE

/**
* @class uDaySummary
* @brief Виджет сводки дня (заготовка).
* @details Пока содержит только статическую метку QLabel из udaysummary.ui.
*          Ввод задач, хранение данных и формирование отчётов не реализованы.
*/
class uDaySummary : public QWidget
{
	Q_OBJECT

public:
	/**
	* @brief Создаёт виджет сводки дня и инициализирует его форму.
	* @param parent Родительский виджет; nullptr — виджет без родителя.
	*/
	explicit uDaySummary(QWidget *parent = nullptr);

	/**
	* @brief Разрушает виджет и освобождает сгенерированную форму.
	*/
	~uDaySummary();

private:
	Ui::uDaySummary *ui;	//!< Указатель на сгенерированную форму.
};

#endif // UDAYSUMMARY_H
