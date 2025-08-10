#include "mainwindow.h"
#include "mywidget.h"


#include <QApplication>
#include <QSize>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;

    // mywidget *home=new mywidget(&w);
    // w.setCentralWidget(home);



    w.show();
    return a.exec();
}
