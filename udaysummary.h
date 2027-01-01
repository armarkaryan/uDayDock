/**
 * @file		udaysummary.h
 * @brief		Модуль виджета сводки дня (заголовочный файл).
 * @details		Содержит объявления класса uDaySummary — виджета отображения
 *				и редактирования данных выбранного дня: запланированных
 *				и выполненных пунктов. Список запланированных и список
 *				выполненных пунктов независимы и могут иметь разную длину.
 *				История изменений модуля ведётся в этом файле.
 *
 * @author		Артур Маркарян
 * @date		02.01.2027
 * @version		0.2.2.1
 * @license		LGPLv3
 * @copyright	Arthur Markaryan
 *
 * @par Changelog:
 * 02.01.2027	v0.2.2.1	Arthur Markaryan - fix: show the day description in the separate single-line
 *							l_DayDescription label with elision and prevent l_Date from wrapping;
 *							refactor: updateDateLabel.
 * 01.01.2027	v0.2.2.0	Arthur Markaryan - feat: add an editable day title displayed after the bold date and weekday prefix;
 *							read and write the day title in the text report.
 * 01.01.2027	v0.2.1.0	Arthur Markaryan - refactor: set name of the day to upper case.
 * 01.01.2027	v0.2.0.0	Arthur Markaryan - feat: implement editable planned and completed lists with per-date storage,
 *							report import/export and Doxygen-documented API; license: switch module to LGPLv3.
 * 01.01.2027	v0.1.0.1	Arthur Markaryan - feat: add module version constants;
 *							docs: describe the placeholder widget accurately, add Doxygen comments;
 *							style: use tabs.
 * 30.12.2026	v0.1.0.0	Arthur Markaryan - feat: Initial implementation.
 *
 * @see			uDaySummary, DayData
 */

#ifndef _UDAYSUMMARY_H_
#define _UDAYSUMMARY_H_

#include <QDate>
#include <QLabel>
#include <QMap>
#include <QStringList>
#include <QWidget>

class QListWidget;

/* Module version ------------------------------------------------------------*/

//! uDaySummary module version number (версия виджета сводки дня).
#define UDAY_SUMMARY_NAME			"uDaySummary"
#define UDAY_SUMMARY_VERSION_MAIN	(0x00U)	/*!< [31:24] main version */
#define UDAY_SUMMARY_VERSION_SUB1	(0x02U)	/*!< [23:16] sub1 version */
#define UDAY_SUMMARY_VERSION_SUB2	(0x02U)	/*!< [15:8]  sub2 version */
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
 * @struct DayData
 * @brief Данные одного дня: независимые списки запланированных и выполненных пунктов.
 * @details Один пункт может занимать несколько строк. Количество элементов
 *			в planned и completed не обязано совпадать; сопоставление
 *			запланированных и выполненных пунктов не хранится.
 */
struct DayData
{
	QString title;			//!< Название (описание) дня.
	QStringList planned;	//!< Запланированные пункты дня.
	QStringList completed;	//!< Выполненные пункты дня.
};

/**
 * @class ElidedLabel
 * @brief Однострочная надпись, сокращающая длинный текст многоточием.
 * @details Полный текст остаётся в QLabel::text(); при отрисовке он
 *			сокращается справа по ширине надписи, поэтому длинное описание
 *			не переносится на несколько строк и не увеличивает высоту строки.
 */
class ElidedLabel : public QLabel
{
public:
	/**
	 * @brief Создаёт однострочную надпись с выравниванием по левому краю.
	 * @param parent Родительский виджет; nullptr — виджет без родителя.
	 */
	explicit ElidedLabel(QWidget *parent = nullptr);

protected:
	/**
	 * @brief Рисует текст, сокращённый по ширине содержимого надписи.
	 * @param event Событие перерисовки; параметр не используется.
	 */
	void paintEvent(QPaintEvent *event) override;
};

/**
 * @class uDaySummary
 * @brief Виджет отображения и редактирования данных выбранного дня.
 * @details Показывает дату и два независимых списка: «Запланировано»
 *			и «Выполнено». Пункты можно добавлять, редактировать и удалять;
 *			в групповых заголовках выводятся раздельные счётчики. Данные
 *			хранятся в памяти по датам в течение сеанса и могут быть
 *			загружены из текстового отчёта или сохранены в него. Дата
 *			и день недели выводятся жирным в l_Date, название дня —
 *			обычным шрифтом в отдельной однострочной надписи l_DayDescription;
 *			длинное название сокращается в ней многоточием.
 */
class uDaySummary : public QWidget
{
	Q_OBJECT

public:
	/**
	 * @brief Создаёт виджет сводки дня для текущей системной даты.
	 * @param parent Родительский виджет; nullptr — виджет без родителя.
	 */
	explicit uDaySummary(QWidget *parent = nullptr);

	/**
	 * @brief Разрушает виджет и освобождает сгенерированную форму.
	 */
	~uDaySummary();

	/**
	 * @brief Возвращает дату, данные которой сейчас показаны.
	 * @return Текущая дата виджета или недействительная QDate, если дата не задана.
	 */
	QDate currentDate() const;

	/**
	 * @brief Возвращает название (описание) текущего дня.
	 * @return Название дня; пустая строка, если название не задано.
	 */
	QString dayTitle() const;

	/**
	 * @brief Возвращает копию данных текущей даты.
	 * @return Название дня и независимые списки запланированных и выполненных пунктов.
	 */
	DayData dayData() const;

	/**
	 * @brief Возвращает копию данных указанной даты.
	 * @param date Дата, для которой нужны данные.
	 * @return Данные дня; для неизвестной даты оба списка пусты.
	 */
	DayData dayDataForDate(const QDate &date) const;

	/**
	 * @brief Заменяет данные указанной даты.
	 * @param date Дата; недействительная дата игнорируется.
	 * @param data Новые списки пунктов. Пустые строки и пробелы по краям
	 *			   пунктов отбрасываются, многострочный текст сохраняется.
	 * @details Если date совпадает с текущей датой, отображение обновляется.
	 *			Для date создаётся или заменяется запись, даже если списки пусты.
	 */
	void setDayData(const QDate &date, const DayData &data);

	/**
	 * @brief Задаёт название (описание) текущего дня.
	 * @param title Новое название; пустая строка удаляет название.
	 * @details Пробелы по краям и переводы строк отбрасываются. После изменения
	 *			обновляются надписи l_Date и l_DayDescription и испускается dataChanged().
	 */
	void setDayTitle(const QString &title);

	/**
	 * @brief Возвращает количество дат, для которых есть записи в памяти.
	 * @return Число записей, включая даты с пустыми списками.
	 */
	int dayCount() const;

	/**
	 * @brief Загружает текстовый отчёт из файла в кодировке UTF-8.
	 * @param fileName Путь к файлу отчёта.
	 * @param errorMessage Необязательный приёмник текста ошибки.
	 * @return true при успешном разборе; false при ошибке чтения или формата.
	 * @details Прежние данные в памяти заменяются датами из отчёта.
	 */
	bool loadReport(const QString &fileName, QString *errorMessage = nullptr);

	/**
	 * @brief Загружает текстовый отчёт из строки.
	 * @param reportText Содержимое отчёта в поддерживаемом текстовом формате.
	 * @return true, если найдена хотя бы одна дата; иначе данные не меняются.
	 */
	bool loadReportText(const QString &reportText);

	/**
	 * @brief Сохраняет все данные в текстовый отчёт в кодировке UTF-8.
	 * @param fileName Путь к файлу; существующий файл заменяется атомарно.
	 * @param errorMessage Необязательный приёмник текста ошибки.
	 * @return true при успешной записи.
	 */
	bool saveReport(const QString &fileName, QString *errorMessage = nullptr) const;

	/**
	 * @brief Формирует текстовый отчёт по всем датам в памяти.
	 * @return Отчёт в каноническом формате с датами по возрастанию, заголовками
	 *		   «Запланировано» и «Выполнено» и маркерами «•».
	 * @details Многострочные пункты при экспорте записываются одной строкой.
	 */
	QString reportText() const;

public slots:
	/**
	 * @brief Выбирает дату и показывает сохранённые для неё данные.
	 * @param date Новая дата; недействительное значение игнорируется.
	 */
	void setDate(const QDate &date);

signals:
	/**
	 * @brief Испускается после изменения выбранной даты.
	 * @param date Новая выбранная дата.
	 */
	void dateChanged(const QDate &date);

	/**
	 * @brief Испускается после изменения данных любой даты.
	 * @param date Дата, данные которой изменились.
	 */
	void dataChanged(const QDate &date);

protected:
	/**
	 * @brief Обрабатывает нажатие на дату l_Date или описание l_DayDescription.
	 * @param watched Объект, для которого установлен фильтр событий.
	 * @param event Событие Qt.
	 * @return true, если событие обработано как открытие редактора названия дня.
	 * @details Нажатие левой кнопкой мыши (в том числе синтезируемое касанием
	 *			на планшете) на любую из этих надписей открывает диалог
	 *			редактирования названия дня.
	 */
	bool eventFilter(QObject *watched, QEvent *event) override;

private:
	//! Возвращает редактируемый список виджета: запланированный или выполненный.
	QListWidget *listFor(bool planned) const;

	//! Возвращает изменяемый список пунктов текущей даты.
	QStringList &itemsFor(bool planned);

	//! Добавляет пункт в выбранный список после ввода текста пользователем.
	void addItem(bool planned);

	//! Редактирует текущий пункт выбранного списка.
	void editSelectedItem(bool planned);

	//! Удаляет текущий пункт выбранного списка после подтверждения.
	void removeSelectedItem(bool planned);

	//! Открывает диалог редактирования названия (описания) текущего дня.
	void editDayTitle();

	//! Открывает диалог выбора файла и загружает отчёт.
	void importReportFromFile();

	//! Открывает диалог сохранения и записывает отчёт.
	void exportReportToFile();

	//! Перестраивает оба списка по данным текущей даты и обновляет счётчики.
	void refreshLists();

	//! Обновляет заголовок с датой и днём недели.
	void updateDateLabel();

	//! Обновляет заголовки групп с раздельными счётчиками пунктов.
	void updateCounts();

	//! Включает или отключает кнопки «Изменить» и «Удалить» по наличию выбора.
	void updateActions();

	Ui::uDaySummary *ui;	//!< Указатель на сгенерированную форму.
	QDate m_date;			//!< Дата, данные которой сейчас отображаются.
	QMap<QDate, DayData> m_days;	//!< Данные дней, сохранённые в памяти.
};

#endif // _UDAYSUMMARY_H_
