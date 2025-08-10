#ifndef MYWIDGET_H
#define MYWIDGET_H

#include <QWidget>
#include <QPainter>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QProcess>
#include "mywidget1.h"

// QT_BEGIN_NAMESPACE
// namespace Ui {class mywidget;}
// QT_END_NAMESPACE

class mywidget : public QWidget
{
    Q_OBJECT

// private:
//     Ui::mywidget *ui;
public:
    QGridLayout *layout;
    QPushButton *start;
    mywidget1 *page1;
    QPushButton *saved;
    QPushButton *shop;
    QString str="开始游戏";

public:
    explicit mywidget(QWidget *parent = nullptr);
    // ~mywidget();
    void paintEvent(QPaintEvent *event);
    void paintButton();//绘制start


public slots:

signals:

};

#endif // MYWIDGET_H
