/**
 * @file        udaydockwindow.cpp
 * @brief       Модуль главного окна приложения uDayDock (реализация).
 * @details     Содержит реализацию класса uDayDockWindow: конструктор,
 *              инициализацию формы, связывание календаря со сводкой дня,
 *              адаптивную компоновку и деструктор.
 *
 * @author      Артур Маркарян
 * @date        01.01.2027
 * @version     0.1.2.0
 * @license		LGPLv3
 * @copyright   Arthur Markaryan
 *
 * @see         udaydockwindow.h
 */

#include "udaydockwindow.h"
#include "udaysummary.h"
#include "./ui_udaydockwindow.h"

#include <QBoxLayout>
#include <QCalendarWidget>
#include <QResizeEvent>

namespace {

constexpr int kNarrowWindowWidth = 900;

} // namespace

uDayDockWindow::uDayDockWindow(QWidget *parent)
	: QMainWindow(parent)
	, ui(new Ui::uDayDockWindow)
{
	ui->setupUi(this);

	connect(ui->cw_Calendar, &QCalendarWidget::selectionChanged, this, [this]() {
		ui->w_DaySummary->setDate(ui->cw_Calendar->selectedDate());
	});
	ui->w_DaySummary->setDate(ui->cw_Calendar->selectedDate());

	updateLayoutDirection();
}

uDayDockWindow::~uDayDockWindow()
{
	delete ui;
}

void uDayDockWindow::resizeEvent(QResizeEvent *event)
{
	QMainWindow::resizeEvent(event);
	updateLayoutDirection();
}

void uDayDockWindow::updateLayoutDirection()
{
	const bool narrow = width() < kNarrowWindowWidth;
	ui->horizontalLayout->setDirection(narrow
		? QBoxLayout::TopToBottom
		: QBoxLayout::LeftToRight);

	// На широком экране часы с календарём занимают 3/5 ширины, сводка дня — 2/5.
	// На узком экране те же пропорции задают распределение высоты.
	ui->horizontalLayout->setStretch(0, 3);
	ui->horizontalLayout->setStretch(1, 2);
}
