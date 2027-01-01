/**
 * @file		udaysummary.cpp
 * @brief		Модуль виджета сводки дня (реализация).
 * @details		Содержит реализацию класса uDaySummary: конструктор,
 *				инициализацию формы из udaysummary.ui и деструктор.
 *
 * @author		Артур Маркарян
 * @date		01.01.2027
 * @version 	0.1.0.1
 * @license		LGPLv3
 * @copyright	Arthur Markaryan
 *
 * @see			udaysummary.h
 */

#include "udaysummary.h"
#include "ui_udaysummary.h"

uDaySummary::uDaySummary(QWidget *parent)
	: QWidget(parent)
	, ui(new Ui::uDaySummary)
{
	ui->setupUi(this);
}

uDaySummary::~uDaySummary()
{
	delete ui;
}
