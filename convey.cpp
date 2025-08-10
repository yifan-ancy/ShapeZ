#include "convey.h"
#include<iostream>

convey::convey(const QPixmap &pixmap,QWidget *parent)
    : QWidget{parent},originalPixmap(pixmap),isDragging(false),dragPixmap(pixmap)
{
    //std::cout<<isDragging;
    timer=new QTimer(this);
    connect(timer,&QTimer::timeout,this,&convey::repaint);
    timer->start(30);



}

void convey::paintEvent(QPaintEvent* event){
    QPainter painter(this);
    if (isDragging) {
        painter.setOpacity(0.5); // 设置绘制时的透明度
        painter.drawPixmap(0,0,width(),height(),QPixmap(":/img/conveyor.png"));
        std::cout<<isDragging;
    }
    std::cout<<isDragging;

}

void convey::mousePressEvent(QMouseEvent *event){
    if(event->button()==Qt::LeftButton){
        isDragging=true;
        std::cout<<"turn";
        dragOffset= event->pos() - frameGeometry().topLeft();
    }
}

void convey::mouseMoveEvent(QMouseEvent *event){
    if(isDragging){
        this->move(event->globalPosition().toPoint()-dragOffset);
        repaint();
        std::cout<<"pppp";
    }

}












