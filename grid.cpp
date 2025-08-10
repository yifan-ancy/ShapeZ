#include "grid.h"
#include <iostream>
grid::grid(QWidget *parent)
    : QWidget{parent}
{
    this->resize(990,600);
    // //网格布局
    // mygrid=new QGridLayout(this);
    // mygrid->setSpacing(0);
    // for(int i=0;i<y_num;i++){
    //     for(int j=0;j<x_num;j++){
    //         QPushButton *button=new QPushButton;
    //         mygrid->addWidget(button,i,j);
    //         button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    //     }
    // }
    // this->setStyleSheet(
    //     "QGridLayout {"
    //     "    border: 0.05px solid black;"  // 显示网格布局的外边框
    //     "}"
    //     "QPushButton {"
    //     "    border: 1px solid gray;"  // 显示按钮的边框
    //     "    margin: 0px;"             // 按钮与网格线之间的间隔
    //     "    padding: 0px;"            // 按钮内部的填充
    //     "}"
    //     );


    // for(int i=0;i<=this->height();i=i+(this->height())/y_num){
    //     for(int j=0;j<=this->width();j=j+(this->width())/x_num){
    //         QPushButton *button = new QPushButton;

    //     }
    // }

}




// void grid::paintEvent(QPaintEvent *event){
//     QPainter painter(this);
//     QPen pen(Qt::SolidLine);
//     pen.setColor(Qt::black);
//     pen.setWidthF(0.1);
//     painter.setPen(pen);
//     for(int i=0;i<=this->height();i=i+(this->height())/y_num){
//         painter.drawLine(0,i,this->width(),i);
//     }
//     for(int j=0;j<=this->width();j=j+(this->width())/x_num){
//         painter.drawLine(j,0,j,this->height());
//     }
// }

