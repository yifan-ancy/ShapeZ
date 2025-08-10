#ifndef LOCAL_H
#define LOCAL_H

#include <QDialog>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QApplication>
#include "globalcontrol.h"
#include <QTimer>

class local:public QDialog
{
public:
    local(QWidget *parent=nullptr);
    void updateLabel();


    // int timeArray1[3]={2000,1000,500};
    // int conveyorIndex=0;
    // int conveyorCircle=timeArray1[0];


    // int minerIndex=0;

    // int cutterIndex=0;

    // int generateMode=3;
    // int cutterMode=2;



    static int timeArray1[3];
    static int conveyorIndex;
    static int conveyorCircle;

    static int minerIndex;
    static int cutterIndex;

    static int generateMode;
    static int cutterMode;


private slots:
    void onButton1Clicked();
    void onButton2Clicked();
    void onButton3Clicked();
private:
    QLabel* label1;
    QPushButton *button1;
    QPushButton *button2;
    QPushButton *button3;


    GlobalControl gold1;
    QTimer *refresh=new QTimer(this);

private:

};

#endif // LOCAL_H
