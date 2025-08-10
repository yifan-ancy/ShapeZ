#ifndef MYWIDGET2_H
#define MYWIDGET2_H
#include "mywidget1.h"

class mywidget2:public mywidget1
{
public:
    mywidget2(QWidget *parent = nullptr);
    QString centerName=":/img/center2.png";
};

#endif // MYWIDGET2_H
