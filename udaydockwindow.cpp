/**
 * @file        udaydockwindow.cpp
 * @brief       Модуль главного окна приложения uDayDock (реализация).
 * @details     Содержит реализацию класса uDayDockWindow: конструктор,
 *              инициализацию формы из udaydockwindow.ui и деструктор.
 *
 * @author      Артур Маркарян
 * @date        01.01.2027
 * @version     0.1.1.2
 * @license		LGPLv3
 * @copyright   Arthur Markaryan
 *
 * @see         udaydockwindow.h
 */

#include "udaydockwindow.h"
#include "./ui_udaydockwindow.h"

uDayDockWindow::uDayDockWindow(QWidget *parent)
	: QMainWindow(parent)
	, ui(new Ui::uDayDockWindow)
{
	ui->setupUi(this);
}

uDayDockWindow::~uDayDockWindow()
{
	delete ui;
}
