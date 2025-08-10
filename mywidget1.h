#ifndef MYWIDGET1_H
#define MYWIDGET1_H

#include <QWidget>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QPushButton>
#include <QPainter>

#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QApplication>
#include <iostream>

#include <QPropertyAnimation>
#include <QGraphicsProxyWidget>
#include <QMessageBox>

// #include "grid.h"
#include "convey.h"
// #include "tools.h"
#include "globalcontrol.h"
#include "local.h"
#include "success.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>
#include <QIODevice>
#include <QTextStream>

class mywidget1 : public QWidget
{
    Q_OBJECT
public:
    local *localW1=new local(this);

    success s1;
    QString centerName=":/img/center1.2.jpg";

    explicit mywidget1(QWidget *parent = nullptr);
    void paintEvent(QPaintEvent *);
    int xx=33;
    int yy=18;
    int get=0;//鼠标是否带动了tools
    int state[33][18]={0};//方块状态,是交付中心-1，没有东西是0，有传送带是1，有开采器是2
    int upState[33][18]={0};//切割机是3，垃圾桶是4
    int direction[33][18];//工具方向，向上是0，向右是1，向下是2，向左是3
    int directionCutter[33][18]={0};//
    int haveMine[33][18]={0};//是否有矿，没有是0，圆形是1，方形是2
    int gridSize=30;
    int cursor=0;//鼠标拖动的工具是什么，没有是0，传送带是1，开采器是2，切割机是3，垃圾桶是4
    int cursorDirection=0;//工具方向，向上是0，向右是1，向下是2，向左是3



    QPixmap images[5]={QPixmap(":/img/conveyor.png"),
                         QPixmap(":/img/miner.png"),
                         QPixmap(":/cutter_com.png"),
                         QPixmap(":/img/eraser.png"),
                         QPixmap(":/img/spinner.png")};

    QPixmap mineImage[4]={QPixmap(":/img/circle.png"),
                            QPixmap(":/img/rectangle.png"),
                            QPixmap(":/img/left_rectangle.png"),
                            QPixmap(":/img/right_rectangle.png")};

    void timeUpdate();
    void mousePressEvent(QMouseEvent *event);
    void leftPress();
    void rightPress();
    void putImage();
    void clearBar();
    void win();
    void cutting();
    void spinning();

    void binClear(QGraphicsProxyWidget *half);
    void localReinforce();

    void recover();
    //void stop();

    //动画
    void generate(int i,int j,int p);
    void move();
    int goOut(int i,int j);


    GlobalControl gold1;

    struct movingLabel{
        QString image;
        QPixmap type;
        QLabel *label;
        QGraphicsProxyWidget *proxy;
        int x;
        int y;
        int direction;
    };

    QJsonObject toJson(const movingLabel &s){
        QJsonObject obj;
        obj["image"]=s.image;
        obj["x"]=s.x;
        obj["y"]=s.y;
        obj["direction"]=s.direction;
        return obj;
    }

    QList<movingLabel> data;
    QList<movingLabel> simiData;
    QJsonArray listToJsonArray(const QList<movingLabel> &list){
        QJsonArray array;
        for(const movingLabel &s:list){
            if(s.image=="\0") continue;
            array.append(toJson(s));
        }
        return array;
    }



private:

    int GenerateFlag=0;
    int CuttingFlag=0;

    bool border(int x,int y);
    bool inCenter(int x,int y);
    // grid *mainArea;
    // tools *bottomArea;
    // QVBoxLayout *mainLayout;
    //QGridLayout *mygrid;
    bool isTimePause=false;

    int x_num=33;
    int y_num=20;

    int gridX=0;
    int gridY=0;

    int centerX=18;
    int centerY=4;
    int centerSizeCounter=4;



    //convey *c;

    //QTimer *timer=new QTimer(this);
    QTimer *timerG=new QTimer(this);
    QTimer *timerM=new QTimer(this);
    QTimer *timerC=new QTimer(this);//检查是否到交付中心
    QTimer *timerCutting=new QTimer(this);
public:
    int count1=0,count2=0,count3=0;
    QString str1=QString::number(count1);
    QString str2=QString::number(count2);
    QString str3=QString::number(count3);

    QGraphicsScene *scene = new QGraphicsScene(this);
    QGraphicsView *view = new QGraphicsView(scene,this);

    QRect rectClear;
    //QList<QGraphicsItem *>items;
    //QGraphicsRectItem *rectItem;

    // QPixmap createImage;
    // QPixmap createImageScaled;
    // QGraphicsPixmapItem *create;
    // std::vector<QGraphicsPixmapItem *> onTheWay;

    //QList<QLabel *> labels;
    struct MyPair{

        int shape;
        int orientation;
        int canGo;
    };

    QList<MyPair> labelsProperty;
    QList<QGraphicsProxyWidget *> labels;
    QList<MyPair> barsProperty;
    QList<QGraphicsProxyWidget *> bars;

signals:

public slots:
    //void updateLabel();
    void generateAndMove();
};

#endif // MYWIDGET1_H
