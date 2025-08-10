#include "mywidget.h"
#include <QPushButton>

mywidget::mywidget(QWidget *parent)
    : QWidget{parent}
{
    paintButton();
    //switchPage();
}

void mywidget::paintEvent(QPaintEvent* event){
    QPainter painter(this);
    painter.drawPixmap(0,0,width(),height(),QPixmap(":/1.bmp.jpg"));
}

// void mywidget::switchPage(){

//     connect(start,&QPushButton::clicked,[=](){
//         page1=new mywidget1;
//         //切换窗口：把原页面隐藏，把新页面显示
//         this->hide();//页面home隐藏未释放

//         //page1->show();//page1显示
//     });
// }

void mywidget::paintButton(){
    layout=new QGridLayout(this);
    setLayout(layout);
    start=new QPushButton(str);
    start->setFixedSize(180,80);
    start->setStyleSheet("font-family:Arail;font-size:18pt;font-weight:bold;");

    saved=new QPushButton("读取存档");
    saved->setFixedSize(180,80);
    saved->setStyleSheet("font-family:Arail;font-size:18pt;font-weight:bold;");

    shop=new QPushButton("商店");
    shop->setFixedSize(180,80);
    shop->setStyleSheet("font-family:Arail;font-size:18pt;font-weight:bold;");

    // 假设布局中有3行，设置第2行（索引为1）的拉伸因子大于其他行
    layout->setRowStretch(0, 1); // 第1行拉伸因子设置为1
    layout->setRowStretch(1, 1); // 第2行拉伸因子设置为2（偏下）
    layout->setRowStretch(2, 1); // 第3行拉伸因子设置为1

    // // 假设布局中有2列，设置第1列的拉伸因子使按钮在水平方向上居中
    // layout->setColumnStretch(0, 1);
    // layout->setColumnStretch(1, 1); // 第2列拉伸因子大于第1列，使按钮靠中间
    // layout->setColumnStretch(2, 1);

    layout->addWidget(start,1,1);
    layout->addWidget(saved,2,1);
    layout->addWidget(shop,3,1);
}












