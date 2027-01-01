/**
 * @file		udaysummary.cpp
 * @brief		Модуль виджета сводки дня (реализация).
 * @details		Содержит реализацию класса uDaySummary: отображение и
 *				редактирование независимых списков запланированных
 *				и выполненных пунктов, хранение данных по датам в памяти,
 *				загрузку и сохранение текстового отчёта.
 *
 * @author		Артур Маркарян
 * @date		02.01.2027
 * @version		0.2.2.1
 * @license		LGPLv3
 * @copyright	Arthur Markaryan
 *
 * @see			udaysummary.h
 */

#include "udaysummary.h"
#include "ui_udaysummary.h"

#include <QDir>
#include <QEvent>
#include <QFile>
#include <QFileDialog>
#include <QInputDialog>
#include <QListWidget>
#include <QLocale>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPainter>
#include <QPushButton>
#include <QRegularExpression>
#include <QSaveFile>
#include <QSignalBlocker>
#include <QStyle>

namespace {

enum class ReportSection {
	None,
	Planned,
	Completed
};

enum class ItemStyle {
	Unknown,
	Plain,
	Bullet,
	Hash,
	Dash
};

//! Убирает пробелы по краям и пустые строки, сохраняя многострочный текст пункта.
QString normalizeItemText(const QString &value)
{
	QString text = value;
	text.replace(QStringLiteral("\r\n"), QStringLiteral("\n"));
	text.replace(QLatin1Char('\r'), QLatin1Char('\n'));

	QStringList lines = text.split(QLatin1Char('\n'));
	for (QString &line : lines)
		line = line.trimmed();
	lines.removeAll(QString());
	return lines.join(QLatin1Char('\n'));
}

//! Приводит название дня к одной строке без пробелов по краям.
QString normalizeDayTitle(const QString &value)
{
	return value.simplified();
}

//! Убирает разметку Confluence, которая встречается в строках отчёта.
QString cleanReportLine(QString text)
{
	text = text.trimmed();
	while (text.endsWith(QLatin1Char('\\'))) {
		text.chop(1);
		text = text.trimmed();
	}

	if (text.startsWith(QStringLiteral("* ")))
		text = QStringLiteral("- ") + text.mid(2);
	else if (text.startsWith(QStringLiteral("-- ")))
		text = QStringLiteral("- ") + text.mid(3);

	const QRegularExpression bold(QStringLiteral(R"(\*([^*\n]+)\*)"));
	QString previous;
	do {
		previous = text;
		text.replace(bold, QStringLiteral("\\1"));
	} while (text != previous);

	return text.trimmed();
}

//! Разбирает поддерживаемые варианты текстового отчёта в данные по датам.
QMap<QDate, DayData> parseReport(const QString &reportText)
{
	QMap<QDate, DayData> days;
	const QRegularExpression dateExpression(QStringLiteral(R"(^\s*\[(\d{2}\.\d{2}\.\d{4})\]\s*-)"));
	const QRegularExpression titleExpression(QStringLiteral(R"(^\s*\[\d{2}\.\d{2}\.\d{4}\]\s*-\s*[^:\r\n]*:\s*(.*?)\s*$)"));
	const QRegularExpression lineBreakExpression(QStringLiteral(R"(\r\n|\n|\r)"));
	const QRegularExpression leadingNonWord(QStringLiteral(R"(^[^\p{L}\p{N}]+)"),
		QRegularExpression::UseUnicodePropertiesOption);
	const QRegularExpression sectionExpression(QStringLiteral(R"(^(Запланировано|Выполнено)\s*:?\s*$)"),
		QRegularExpression::UseUnicodePropertiesOption);

	const QStringList lines = reportText.split(lineBreakExpression);
	QDate currentDate;
	ReportSection section = ReportSection::None;
	ItemStyle style = ItemStyle::Unknown;

	for (const QString &line : lines) {
		const QRegularExpressionMatch dateMatch = dateExpression.match(line);
		if (dateMatch.hasMatch()) {
			const QDate parsedDate = QDate::fromString(dateMatch.captured(1), QStringLiteral("dd.MM.yyyy"));
			currentDate = parsedDate;
			section = ReportSection::None;
			style = ItemStyle::Unknown;
			if (parsedDate.isValid()) {
				if (!days.contains(parsedDate))
					days.insert(parsedDate, DayData());
				const QRegularExpressionMatch titleMatch = titleExpression.match(line);
				if (titleMatch.hasMatch()) {
					const QString title = normalizeDayTitle(titleMatch.captured(1));
					if (!title.isEmpty() && days[parsedDate].title.isEmpty())
						days[parsedDate].title = title;
				}
			}
			continue;
		}

		if (!currentDate.isValid())
			continue;

		const QString trimmed = line.trimmed();
		if (trimmed.isEmpty())
			continue;

		if (trimmed.startsWith(QStringLiteral("//---"))) {
			section = ReportSection::None;
			style = ItemStyle::Unknown;
			continue;
		}

		QString heading = trimmed;
		const bool isHeading = heading.startsWith(QStringLiteral("h1."), Qt::CaseInsensitive)
			|| heading.startsWith(QStringLiteral("h2."), Qt::CaseInsensitive);
		if (heading.startsWith(QStringLiteral("h2."), Qt::CaseInsensitive)) {
			heading = heading.mid(3).trimmed();
			heading.remove(leadingNonWord);
			const QRegularExpressionMatch sectionMatch = sectionExpression.match(heading);
			if (sectionMatch.hasMatch()) {
				section = sectionMatch.captured(1) == QStringLiteral("Запланировано")
					? ReportSection::Planned
					: ReportSection::Completed;
				style = ItemStyle::Unknown;
			}
			continue;
		}

		if (heading.startsWith(QStringLiteral("h1."), Qt::CaseInsensitive))
			continue;

		heading = trimmed;
		heading.remove(leadingNonWord);
		const QRegularExpressionMatch sectionMatch = sectionExpression.match(heading);
		if (sectionMatch.hasMatch()) {
			section = sectionMatch.captured(1) == QStringLiteral("Запланировано")
				? ReportSection::Planned
				: ReportSection::Completed;
			style = ItemStyle::Unknown;
			continue;
		}

		if (isHeading || section == ReportSection::None)
			continue;

		const bool startsWithBullet = trimmed.startsWith(QChar(0x2022));
		const bool startsWithHash = trimmed.startsWith(QStringLiteral("# "));
		const bool startsWithDash = trimmed.startsWith(QStringLiteral("- "));
		const bool firstInSection = style == ItemStyle::Unknown;

		if (firstInSection) {
			if (startsWithBullet)
				style = ItemStyle::Bullet;
			else if (startsWithHash)
				style = ItemStyle::Hash;
			else if (startsWithDash)
				style = ItemStyle::Dash;
			else
				style = ItemStyle::Plain;
		}

		bool isNewItem = true;
		switch (style) {
		case ItemStyle::Bullet:
			isNewItem = startsWithBullet;
			break;
		case ItemStyle::Hash:
			isNewItem = startsWithHash;
			break;
		case ItemStyle::Dash:
			isNewItem = startsWithDash;
			break;
		case ItemStyle::Plain: {
			const bool indented = !line.isEmpty() && line.at(0).isSpace();
			const bool continuationMarker = trimmed.startsWith(QStringLiteral("Выполнил"))
				|| trimmed.startsWith(QStringLiteral("*Выполнил"))
				|| trimmed.startsWith(QStringLiteral("TODO:"))
				|| trimmed.startsWith(QStringLiteral("TO DO:"));
			isNewItem = firstInSection || (!indented && !continuationMarker);
			break;
		}
		case ItemStyle::Unknown:
			break;
		}

		QString content = trimmed;
		QStringList &items = section == ReportSection::Planned
			? days[currentDate].planned
			: days[currentDate].completed;

		if (isNewItem) {
			if (style == ItemStyle::Bullet || style == ItemStyle::Hash || style == ItemStyle::Dash)
				content = trimmed.mid(1).trimmed();
			content = cleanReportLine(content);
			if (!content.isEmpty())
				items.append(content);
		} else {
			content = cleanReportLine(content);
			if (!content.isEmpty() && !items.isEmpty())
				items.last() += QLatin1Char('\n') + content;
		}
	}

	return days;
}

//! Записывает один пункт в каноническом формате отчёта.
void appendReportItem(QString &report, const QString &item)
{
	const QString singleLine = item.simplified();
	if (!singleLine.isEmpty())
		report += QStringLiteral("• ") + singleLine + QLatin1Char('\n');
}

} // namespace

ElidedLabel::ElidedLabel(QWidget *parent)
	: QLabel(parent)
{
	setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
}

void ElidedLabel::paintEvent(QPaintEvent *)
{
	QPainter painter(this);
	painter.setFont(font());

	const QRect area = contentsRect();
	const QString visibleText = fontMetrics().elidedText(text(), Qt::ElideRight, area.width());
	style()->drawItemText(&painter, area, int(alignment()), palette(), isEnabled(),
		visibleText, foregroundRole());
}

uDaySummary::uDaySummary(QWidget *parent)
	: QWidget(parent)
	, ui(new Ui::uDaySummary)
{
	ui->setupUi(this);

	ui->l_Date->installEventFilter(this);
	ui->l_Date->setCursor(Qt::PointingHandCursor);
	ui->l_DayDescription->installEventFilter(this);
	ui->l_DayDescription->setCursor(Qt::PointingHandCursor);

	// Поле даты и кнопки имеют фиксированную ширину, а описание дня
	// занимает всё оставшееся место в строке заголовка.
	ui->horizontalLayout->setStretch(0, 0);
	ui->horizontalLayout->setStretch(1, 1);
	ui->horizontalLayout->setStretch(2, 0);
	ui->horizontalLayout->setStretch(3, 0);

	ui->verticalLayoutRoot->setStretchFactor(ui->gb_Planned, 1);
	ui->verticalLayoutRoot->setStretchFactor(ui->gb_Completed, 1);
	ui->lw_Planned->setResizeMode(QListView::Adjust);
	ui->lw_Completed->setResizeMode(QListView::Adjust);

	connect(ui->pb_AddPlanned, &QPushButton::clicked, this, [this]() { addItem(true); });
	connect(ui->pb_EditPlanned, &QPushButton::clicked, this, [this]() { editSelectedItem(true); });
	connect(ui->pb_RemovePlanned, &QPushButton::clicked, this, [this]() { removeSelectedItem(true); });
	connect(ui->pb_AddCompleted, &QPushButton::clicked, this, [this]() { addItem(false); });
	connect(ui->pb_EditCompleted, &QPushButton::clicked, this, [this]() { editSelectedItem(false); });
	connect(ui->pb_RemoveCompleted, &QPushButton::clicked, this, [this]() { removeSelectedItem(false); });

	connect(ui->lw_Planned, &QListWidget::itemDoubleClicked, this,
		[this](QListWidgetItem *) { editSelectedItem(true); });
	connect(ui->lw_Completed, &QListWidget::itemDoubleClicked, this,
		[this](QListWidgetItem *) { editSelectedItem(false); });
	connect(ui->lw_Planned, &QListWidget::itemSelectionChanged, this, [this]() { updateActions(); });
	connect(ui->lw_Completed, &QListWidget::itemSelectionChanged, this, [this]() { updateActions(); });

	connect(ui->pb_ImportReport, &QPushButton::clicked, this, [this]() { importReportFromFile(); });
	connect(ui->pb_ExportReport, &QPushButton::clicked, this, [this]() { exportReportToFile(); });

	setDate(QDate::currentDate());
}

uDaySummary::~uDaySummary()
{
	delete ui;
}

QDate uDaySummary::currentDate() const
{
	return m_date;
}

QString uDaySummary::dayTitle() const
{
	return m_days.value(m_date).title;
}

DayData uDaySummary::dayData() const
{
	return m_days.value(m_date);
}

DayData uDaySummary::dayDataForDate(const QDate &date) const
{
	return m_days.value(date);
}

void uDaySummary::setDayData(const QDate &date, const DayData &data)
{
	if (!date.isValid())
		return;

	DayData normalized;
	normalized.title = normalizeDayTitle(data.title);
	for (const QString &item : data.planned) {
		const QString text = normalizeItemText(item);
		if (!text.isEmpty())
			normalized.planned.append(text);
	}
	for (const QString &item : data.completed) {
		const QString text = normalizeItemText(item);
		if (!text.isEmpty())
			normalized.completed.append(text);
	}

	m_days.insert(date, normalized);
	if (date == m_date) {
		refreshLists();
		updateDateLabel();
	}
	emit dataChanged(date);
}

void uDaySummary::setDayTitle(const QString &title)
{
	if (!m_date.isValid())
		return;

	const QString normalized = normalizeDayTitle(title);
	const QString current = dayTitle();
	if (normalized == current)
		return;

	m_days[m_date].title = normalized;
	updateDateLabel();
	emit dataChanged(m_date);
}

int uDaySummary::dayCount() const
{
	return m_days.size();
}

bool uDaySummary::loadReport(const QString &fileName, QString *errorMessage)
{
	QFile file(fileName);
	if (!file.open(QIODevice::ReadOnly)) {
		if (errorMessage) {
			*errorMessage = tr("Не удалось открыть файл «%1»: %2")
				.arg(QDir::toNativeSeparators(fileName), file.errorString());
		}
		return false;
	}

	const QByteArray bytes = file.readAll();
	if (file.error() != QFileDevice::NoError) {
		if (errorMessage) {
			*errorMessage = tr("Не удалось прочитать файл «%1»: %2")
				.arg(QDir::toNativeSeparators(fileName), file.errorString());
		}
		return false;
	}

	QString text = QString::fromUtf8(bytes);
	if (text.startsWith(QChar::ByteOrderMark))
		text.remove(0, 1);

	if (!loadReportText(text)) {
		if (errorMessage) {
			*errorMessage = tr("В файле «%1» не найдено ни одной даты отчёта.")
				.arg(QDir::toNativeSeparators(fileName));
		}
		return false;
	}

	return true;
}

bool uDaySummary::loadReportText(const QString &reportText)
{
	const QMap<QDate, DayData> parsed = parseReport(reportText);
	if (parsed.isEmpty())
		return false;

	m_days = parsed;
	refreshLists();
	updateDateLabel();
	emit dataChanged(m_date);
	return true;
}

bool uDaySummary::saveReport(const QString &fileName, QString *errorMessage) const
{
	QSaveFile file(fileName);
	if (!file.open(QIODevice::WriteOnly)) {
		if (errorMessage) {
			*errorMessage = tr("Не удалось открыть файл «%1» для записи: %2")
				.arg(QDir::toNativeSeparators(fileName), file.errorString());
		}
		return false;
	}

	const QByteArray data = reportText().toUtf8();
	if (file.write(data) != data.size()) {
		if (errorMessage)
			*errorMessage = tr("Не удалось записать отчёт «%1»: %2")
				.arg(QDir::toNativeSeparators(fileName), file.errorString());
		file.cancelWriting();
		return false;
	}

	if (!file.commit()) {
		if (errorMessage)
			*errorMessage = tr("Не удалось сохранить файл «%1»: %2")
				.arg(QDir::toNativeSeparators(fileName), file.errorString());
		return false;
	}

	return true;
}

QString uDaySummary::reportText() const
{
	QString report;
	const QLocale locale(QLocale::Russian);

	for (auto it = m_days.cbegin(); it != m_days.cend(); ++it) {
		const QDate date = it.key();
		QString weekday = locale.dayName(date.dayOfWeek(), QLocale::LongFormat);
		if (!weekday.isEmpty())
			weekday[0] = weekday.at(0).toUpper();

		report += QStringLiteral("[%1] - %2")
			.arg(date.toString(QStringLiteral("dd.MM.yyyy")), weekday);
		const QString title = it.value().title;
		if (!title.isEmpty())
			report += QStringLiteral(": ") + title;
		report += QLatin1Char('\n');
		report += QStringLiteral("Запланировано:\n");
		for (const QString &item : it.value().planned)
			appendReportItem(report, item);
		report += QStringLiteral("Выполнено:\n");
		for (const QString &item : it.value().completed)
			appendReportItem(report, item);
		report += QLatin1Char('\n');
	}

	return report;
}

void uDaySummary::setDate(const QDate &date)
{
	if (!date.isValid())
		return;

	if (m_date == date) {
		updateDateLabel();
		return;
	}

	m_date = date;
	refreshLists();
	updateDateLabel();
	emit dateChanged(date);
}

QListWidget *uDaySummary::listFor(bool planned) const
{
	return planned ? ui->lw_Planned : ui->lw_Completed;
}

QStringList &uDaySummary::itemsFor(bool planned)
{
	DayData &day = m_days[m_date];
	return planned ? day.planned : day.completed;
}

void uDaySummary::addItem(bool planned)
{
	if (!m_date.isValid())
		return;

	QInputDialog dialog(this);
	dialog.setWindowTitle(planned
		? tr("Новый запланированный пункт")
		: tr("Новый выполненный пункт"));
	dialog.setLabelText(tr("Текст пункта (можно несколько строк):"));
	dialog.setOption(QInputDialog::UsePlainTextEditForTextInput, true);
	dialog.setTextValue(QString());
	dialog.resize(480, 320);
	if (dialog.exec() != QDialog::Accepted)
		return;

	const QString text = normalizeItemText(dialog.textValue());
	if (text.isEmpty())
		return;

	itemsFor(planned).append(text);
	refreshLists();
	QListWidget *list = listFor(planned);
	list->setCurrentRow(list->count() - 1);
	updateActions();
	emit dataChanged(m_date);
}

void uDaySummary::editSelectedItem(bool planned)
{
	QListWidget *list = listFor(planned);
	const int row = list->currentRow();
	if (row < 0)
		return;

	QStringList &items = itemsFor(planned);
	if (row >= items.size())
		return;

	QInputDialog dialog(this);
	dialog.setWindowTitle(planned
		? tr("Изменение запланированного пункта")
		: tr("Изменение выполненного пункта"));
	dialog.setLabelText(tr("Текст пункта (можно несколько строк):"));
	dialog.setOption(QInputDialog::UsePlainTextEditForTextInput, true);
	dialog.setTextValue(items.at(row));
	dialog.resize(480, 320);
	if (dialog.exec() != QDialog::Accepted)
		return;

	const QString text = normalizeItemText(dialog.textValue());
	if (text.isEmpty()) {
		QMessageBox::information(this, tr("Изменение пункта"),
			tr("Пустой пункт сохранить нельзя. Для удаления используйте кнопку «Удалить»."));
		return;
	}
	if (text == items.at(row))
		return;

	items[row] = text;
	refreshLists();
	listFor(planned)->setCurrentRow(row);
	updateActions();
	emit dataChanged(m_date);
}

void uDaySummary::removeSelectedItem(bool planned)
{
	QListWidget *list = listFor(planned);
	const int row = list->currentRow();
	if (row < 0)
		return;

	QStringList &items = itemsFor(planned);
	if (row >= items.size())
		return;

	QString preview = items.at(row).simplified();
	if (preview.size() > 120)
		preview = preview.left(117) + QStringLiteral("...");

	QMessageBox box(QMessageBox::Question,
		planned ? tr("Удаление запланированного пункта") : tr("Удаление выполненного пункта"),
		tr("Удалить выбранный пункт?\n\n%1").arg(preview),
		QMessageBox::NoButton, this);
	QPushButton *removeButton = box.addButton(tr("Удалить"), QMessageBox::DestructiveRole);
	QPushButton *cancelButton = box.addButton(tr("Отмена"), QMessageBox::RejectRole);
	box.setDefaultButton(cancelButton);
	box.setEscapeButton(cancelButton);
	box.exec();
	if (box.clickedButton() != removeButton)
		return;

	items.removeAt(row);
	refreshLists();
	if (list->count() > 0)
		list->setCurrentRow(qMin(row, list->count() - 1));
	updateActions();
	emit dataChanged(m_date);
}

void uDaySummary::editDayTitle()
{
	if (!m_date.isValid())
		return;

	QInputDialog dialog(this);
	dialog.setWindowTitle(tr("Название дня"));
	dialog.setLabelText(tr("Название (описание) дня:"));
	dialog.setTextValue(dayTitle());
	dialog.resize(480, 180);
	if (dialog.exec() != QDialog::Accepted)
		return;

	setDayTitle(dialog.textValue());
}

bool uDaySummary::eventFilter(QObject *watched, QEvent *event)
{
	const bool isDateArea = watched == ui->l_Date || watched == ui->l_DayDescription;
	if (isDateArea && event->type() == QEvent::MouseButtonRelease) {
		const QMouseEvent *mouseEvent = static_cast<const QMouseEvent *>(event);
		if (mouseEvent->button() == Qt::LeftButton) {
			editDayTitle();
			return true;
		}
	}

	return QWidget::eventFilter(watched, event);
}

void uDaySummary::importReportFromFile()
{
	const QString fileName = QFileDialog::getOpenFileName(this, tr("Импорт отчёта"), QString(),
		tr("Текстовые отчёты (*.txt);;Все файлы (*)"));
	if (fileName.isEmpty())
		return;

	bool hasData = false;
	for (auto it = m_days.cbegin(); it != m_days.cend() && !hasData; ++it) {
		hasData = !it.value().title.isEmpty()
			|| !it.value().planned.isEmpty()
			|| !it.value().completed.isEmpty();
	}
	if (hasData) {
		QMessageBox box(QMessageBox::Question, tr("Импорт отчёта"),
			tr("Импорт заменит все данные, которые сейчас находятся в памяти. Продолжить?"),
			QMessageBox::NoButton, this);
		QPushButton *importButton = box.addButton(tr("Импортировать"), QMessageBox::AcceptRole);
		QPushButton *cancelButton = box.addButton(tr("Отмена"), QMessageBox::RejectRole);
		box.setDefaultButton(cancelButton);
		box.setEscapeButton(cancelButton);
		box.exec();
		if (box.clickedButton() != importButton)
			return;
	}

	QString error;
	if (!loadReport(fileName, &error)) {
		QMessageBox::warning(this, tr("Импорт отчёта"), error);
		return;
	}

	int daysWithItems = 0;
	for (auto it = m_days.cbegin(); it != m_days.cend(); ++it) {
		if (!it.value().title.isEmpty()
			|| !it.value().planned.isEmpty()
			|| !it.value().completed.isEmpty()) {
			++daysWithItems;
		}
	}
	QMessageBox::information(this, tr("Импорт отчёта"),
		tr("Отчёт загружен: дат — %1, из них с пунктами — %2.\nВыберите дату в календаре.")
			.arg(m_days.size()).arg(daysWithItems));
}

void uDaySummary::exportReportToFile()
{
	if (m_days.isEmpty()) {
		QMessageBox::information(this, tr("Экспорт отчёта"), tr("Нет данных для экспорта."));
		return;
	}

	const QString fileName = QFileDialog::getSaveFileName(this, tr("Экспорт отчёта"),
		QStringLiteral("uDayDock_Report.txt"), tr("Текстовые отчёты (*.txt);;Все файлы (*)"));
	if (fileName.isEmpty())
		return;

	QString error;
	if (!saveReport(fileName, &error)) {
		QMessageBox::warning(this, tr("Экспорт отчёта"), error);
		return;
	}
	QMessageBox::information(this, tr("Экспорт отчёта"), tr("Отчёт сохранён."));
}

void uDaySummary::refreshLists()
{
	const DayData data = m_days.value(m_date);

	{
		const QSignalBlocker blocker(ui->lw_Planned);
		ui->lw_Planned->clear();
		ui->lw_Planned->addItems(data.planned);
	}
	{
		const QSignalBlocker blocker(ui->lw_Completed);
		ui->lw_Completed->clear();
		ui->lw_Completed->addItems(data.completed);
	}

	updateCounts();
	updateActions();
}

void uDaySummary::updateDateLabel()
{
	if (!m_date.isValid()) {
		ui->l_Date->setText(tr("Дата не выбрана"));
		ui->l_DayDescription->clear();
		return;
	}

	const QLocale locale(QLocale::Russian);
	QString dayName = locale.dayName(m_date.dayOfWeek(), QLocale::LongFormat);
	if (!dayName.isEmpty())
		dayName[0] = dayName.at(0).toUpper();

	const QString prefix = QStringLiteral("%1 - %2:")
		.arg(locale.toString(m_date, QStringLiteral("dd.MM.yyyy")), dayName);
	const QString title = dayTitle();
	const QString editHint = tr("Нажмите, чтобы изменить название дня");

	ui->l_Date->setText(prefix);
	ui->l_DayDescription->setText(title);
	ui->l_DayDescription->setToolTip(title.isEmpty()
		? editHint
		: title.toHtmlEscaped() + QLatin1Char('\n') + editHint);
}

void uDaySummary::updateCounts()
{
	ui->gb_Planned->setTitle(tr("Запланировано (%1)").arg(ui->lw_Planned->count()));
	ui->gb_Completed->setTitle(tr("Выполнено (%1)").arg(ui->lw_Completed->count()));
}

void uDaySummary::updateActions()
{
	const bool plannedSelected = ui->lw_Planned->currentItem() != nullptr;
	ui->pb_EditPlanned->setEnabled(plannedSelected);
	ui->pb_RemovePlanned->setEnabled(plannedSelected);

	const bool completedSelected = ui->lw_Completed->currentItem() != nullptr;
	ui->pb_EditCompleted->setEnabled(completedSelected);
	ui->pb_RemoveCompleted->setEnabled(completedSelected);
}
