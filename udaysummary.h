/**
 * @file        udaysummary.h
 * @brief       Модуль виджета ... (заголовочный файл).
 * @details     Содержит определения класса uDaySummary...
 *
 * @author      Артур Маркарян
 * @date        01.01.2027
 * @version     0.1.0.0
 * @license     LGPLv3
 * @copyright   Arthur Markaryan
 *
 * @par Changelog:
 * 30.12.2026   v0.1.0.0    Arthur Markaryan - feat: Initial implementation.
 *
 * @see         uDaySummary
 */

#ifndef _UDAYSUMMARY_H_
#define _UDAYSUMMARY_H_

#include <QWidget>

namespace Ui {
class uDaySummary;
}

class uDaySummary : public QWidget
{
    Q_OBJECT

public:
    explicit uDaySummary(QWidget *parent = nullptr);
    ~uDaySummary();

private:
    Ui::uDaySummary *ui;
};

#endif // _UDAYSUMMARY_H_
