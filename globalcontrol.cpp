#include "globalcontrol.h"
int GlobalControl::centerX=18;
int GlobalControl::centerY=4;
int GlobalControl::centerSize=4;


GlobalControl::GlobalControl(QWidget *parent)
    : QWidget{parent}
{
    refresh->setInterval(500);
    refresh->start();
    connect(refresh,&QTimer::timeout,this,&GlobalControl::updateLabel);

    setFixedSize(200,200);
    setWindowFlags(Qt::FramelessWindowHint); // 去除边框
    setStyleSheet("background-color: rgba(255, 255, 255, 128);"); // 设置窗口背景颜色
    hide();
    layout=new QVBoxLayout(this);
    label1=new QLabel("MONEY:"+QString::number(goldnum1),this);
    label1->setAlignment(Qt::AlignCenter);
    layout->addWidget(label1);

    eachMuch=new QPushButton("开采物交付所得金币数量5->10/20金币",this);
    eachMuch->setFixedSize(QSize(180, 40));
    centerBigger=new QPushButton("扩大交付中心大小/20金币",this);
    centerBigger->setFixedSize(QSize(180, 40));
    mineBigger=new QPushButton("扩大矿地面积/20金币",this);
    mineBigger->setFixedSize(QSize(180, 40));
    layout->addWidget(eachMuch);
    layout->addWidget(centerBigger);
    layout->addWidget(mineBigger);
    layout->setAlignment(Qt::AlignTop); // 顶部对齐
    layout->setSpacing(10); // 设置组件间距
    setLayout(layout);

    connect(eachMuch,&QPushButton::clicked,this,&GlobalControl::onEachMuchClicked);
    connect(centerBigger,&QPushButton::clicked,this,&GlobalControl::onCenterBiggerClicked);
    connect(mineBigger,&QPushButton::clicked,this,&GlobalControl::onMineBiggerClicked);

}
int GlobalControl::passNum=1;
int GlobalControl::goldnum1=0;
int GlobalControl::eachPrice=5;

int GlobalControl::mineA=90;
int GlobalControl::mineB=360;
int GlobalControl::mineC=120;
int GlobalControl::mineD=60;
int GlobalControl::mineCircleSize=120;
int GlobalControl::mineSquareSize1=90;
int GlobalControl::mineSquareSize2=120;

void GlobalControl::updateLabel(){
    label1->setText("MONEY"+QString::number(goldnum1));
    eachMuch->setEnabled(goldnum1>=20);
    centerBigger->setEnabled(goldnum1>=20);
    mineBigger->setEnabled(goldnum1>=10);
}

void GlobalControl::onEachMuchClicked(){
    eachPrice=10;
    goldnum1-=20;
}
void GlobalControl::onCenterBiggerClicked(){
    goldnum1-=20;
    centerX=17;
    centerY=4;
    centerSize=6;

}
void GlobalControl::onMineBiggerClicked(){
    goldnum1-=20;
    mineA=90;
    mineB=330;
    mineC=120;
    mineD=30;
    mineCircleSize=150;
    mineSquareSize1=120;
    mineSquareSize2=120;
}
