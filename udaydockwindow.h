#ifndef UDAYDOCKWINDOW_H
#define UDAYDOCKWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class uDayDockWindow;
}
QT_END_NAMESPACE

class uDayDockWindow : public QMainWindow
{
    Q_OBJECT

public:
    uDayDockWindow(QWidget *parent = nullptr);
    ~uDayDockWindow();

private:
    Ui::uDayDockWindow *ui;
};
#endif // UDAYDOCKWINDOW_H
