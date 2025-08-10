#include "local.h"
int local::timeArray1[3]={2000,1000,500};
int local::conveyorIndex=0;
int local::conveyorCircle=timeArray1[0];

// int local::timeArray2[3]={5000,3500,2000};
int local::minerIndex=0;
// int local::minerCircle=timeArray2[0];

// int local::timeArray3[3]={500,300,100};
int local::cutterIndex=0;
// int local::cutterCircle=timeArray3[0];

int local::generateMode=3;
int local::cutterMode=2;

local::local(QWidget *parent){
    refresh->setInterval(500);
    refresh->start();
    connect(refresh,&QTimer::timeout,this,&local::updateLabel);

    setFixedSize(300,400);
    setWindowFlags(Qt::FramelessWindowHint); // 去除边框
    setStyleSheet("background-color: rgba(255, 255, 255, 128);"); // 设置窗口背景颜色
    hide();

    QVBoxLayout *layout=new QVBoxLayout(this);
    label1=new QLabel(this);
    layout->addWidget(label1);

    button1=new QPushButton("10金币/传送带加速",this);
    button1->setEnabled(false);
    layout->addWidget(button1);

    button2=new QPushButton("10金币/开采器加速",this);
    button2->setEnabled(false);
    layout->addWidget(button2);

    button3=new QPushButton("10金币/切割机加速",this);
    button3->setEnabled(false);
    layout->addWidget(button3);

    this->setLayout(layout);

    connect(button1,&QPushButton::clicked,this,&local::onButton1Clicked);
    connect(button2,&QPushButton::clicked,this,&local::onButton2Clicked);
    connect(button3,&QPushButton::clicked,this,&local::onButton3Clicked);
}

void local::updateLabel(){
    label1->setText("现有金币数："+QString::number(gold1.goldnum1)+"      圆形5金币，方形5金币");
    button1->setEnabled(gold1.goldnum1>=10);
    button2->setEnabled(gold1.goldnum1>=10);
    button3->setEnabled(gold1.goldnum1>=10);
}

void local::onButton1Clicked(){
    //传送带加速
    //int now=gold1.goldnum1;
    conveyorIndex++;
    if(conveyorIndex<=2){
        qDebug()<<"index:"<<conveyorIndex<<timeArray1[conveyorIndex];
        conveyorCircle=timeArray1[conveyorIndex];
        gold1.goldnum1-=10;
        //label1->setText("现有金币数："+QString::number(now-10));
    }
    else conveyorCircle=timeArray1[2];
    if(gold1.goldnum1<10) button1->setEnabled(false);

}

void local::onButton2Clicked(){
    //开采器加速
    minerIndex++;
    if(minerIndex==1){generateMode=2;gold1.goldnum1-=10;}
    else if(minerIndex==2){generateMode=1;gold1.goldnum1-=10;}
    //if(minerIndex<=2){
    //     minerCircle=timeArray2[minerIndex];
    //     gold1.goldnum1-=10;
    // }
    // else minerCircle=timeArray2[2];
    if(gold1.goldnum1<10) button2->setEnabled(false);
}

void local::onButton3Clicked(){
    //切割机加速
    cutterIndex++;
    if(cutterIndex==1){cutterMode=1;gold1.goldnum1-=10;}
    // if(cutterIndex<=2){
    //     cutterCircle=timeArray3[cutterIndex];
    //     gold1.goldnum1-=10;
    // }
    // else cutterCircle=timeArray3[2];
    if(gold1.goldnum1<10) button3->setEnabled(false);
}
