#include "firstpass.h"

firstpass::firstpass(QWidget *parent)
    : QWidget{parent}
{
    buttonCreate();
}

void firstpass::paintEvent(QPaintEvent *event){
    QPainter painter(this);
    QPixmap pixmap(":/img/firstpass2.jpg");
    QPixmap scalePixmap=pixmap.scaled(200,100,Qt::KeepAspectRatio,Qt::SmoothTransformation);
    painter.drawPixmap(400,160,scalePixmap);
    QFont font("Arial", 18); // 设置字体为Arial，大小为12
    font.setBold(true);
    painter.setFont(font);
    painter.setPen(Qt::black); // 设置文本颜色为黑色
    QRect rect(450, 120, 100, 30); // 定义一个矩形区域
    painter.drawText(rect, Qt::AlignCenter, "第一关"); // 文本居中对齐
    QRect rect1(440, 270, 120, 30); // 定义一个矩形区域
    painter.drawText(rect1,Qt::AlignCenter,"*10         *5");

}

void firstpass::buttonCreate(){
    button=new QPushButton("确认",this);
    button->setFixedSize(100,30);
    button->move(450,320);
    /*connect(button,&QPushButton::clicked,this,&firstpass::onButtonClicked);*///放在mainwindow里了
}

// void onButtonClicked(){

// }

