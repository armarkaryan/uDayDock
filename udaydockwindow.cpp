/**
 * @file        udaydockwindow.cpp
 * @brief       Модуль главного окна приложения uDayDock (реализация).
 * @details     Содержит реализацию uDayDockWindow: конструктор, деструктор,
 *              слоты обработки сигналов, обновление GUI.
 *
 * @author      Артур Маркарян
 * @date        30.12.2026
 * @version     0.1.1.0
 * @license     LGPLv3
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
