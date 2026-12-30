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
