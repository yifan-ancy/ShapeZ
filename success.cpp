#include "success.h"

success::success(QWidget *parent)
    : QWidget{parent}
{
    setFixedSize(300,300);
    setWindowFlags(Qt::FramelessWindowHint); // 去除边框
    setStyleSheet("background-color: rgba(255, 255, 255, 128);"); // 设置窗口背景颜色

    QVBoxLayout *layout = new QVBoxLayout(this);
    win=new QLabel("恭喜通关！");
    QFont font=QFont("Arial",20,QFont::Bold);
    win->setFont(font);
    layout->addWidget(win);

    ok=new QPushButton("返回首页",this);
    layout->addWidget(ok);
    // 设置布局属性
    layout->setAlignment(Qt::AlignCenter); // 居中对齐
    layout->setSpacing(20); // 设置组件间距

    setLayout(layout);

    hide();

}
