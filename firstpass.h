#ifndef FIRSTPASS_H
#define FIRSTPASS_H

#include <QWidget>
#include <QPainter>
#include <QPushButton>
#include "mywidget1.h"

class firstpass : public QWidget
{
    Q_OBJECT
public:
    explicit firstpass(QWidget *parent = nullptr);
    void paintEvent(QPaintEvent *event);
    void buttonCreate();

public:
    QPushButton *button;

public slots:
    // void onButtonClicked();

signals:
    //void clicked();
};

#endif // FIRSTPASS_H
