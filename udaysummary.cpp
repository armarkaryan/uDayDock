/**
 * @file        udaysummary.cpp
 * @brief       Модуль виджета ... (реализация).
 * @details     Содержит реализацию DaySummary: конструктор, деструктор...
 *
 * @author      Артур Маркарян
 * @date        01.01.2027
 * @version     0.1.0.0
 * @license     LGPLv3
 * @copyright   Arthur Markaryan
 *
 * @see         udaysummary.h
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
