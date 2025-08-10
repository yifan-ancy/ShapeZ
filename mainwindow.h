#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <iostream>
#include <QMainWindow>
#include "mywidget.h"
#include "mywidget1.h"
#include "firstpass.h"
#include "grid.h"
#include <QToolBar>
#include<QToolButton>
#include <QIcon>
#include <QAction>
#include <QApplication>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QGraphicsView>
#include "local.h"
#include "mywidget2.h"

#include "globalcontrol.h"

#include <QFileDialog>
#include <QInputDialog>
#include <QDataStream>
#include <QFile>
#include <QMessageBox>
#include <QVector>

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTextStream>
#include <QDebug>
#include "globalcontrol.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:

    MainWindow(QWidget *parent = nullptr);

    void switchPage1_0();
    void switchPage1_1();

    ~MainWindow();

private:

    GlobalControl a;

    Ui::MainWindow *ui;

    mywidget *home;
    mywidget *home1;
    mywidget *home2;
    firstpass *confirm1;

    mywidget1 *game1;
    mywidget1 *game2;
    mywidget1 *game3;

    QToolBar *toolBar;
    QToolButton *menuButton;
    QWidget *messageWidget;
    QPushButton *menu = new QPushButton("游戏指南", this);
    local *localR=new local(this);

    int newWidth = 30;
    int newHeight = 30;//鼠标图像的长宽





public slots:
    void onStartClicked();
    void onSavedClicked();
    void onShopClicked();
    void backHome();
    void backHome2();

    void onStartClicked2();
    void onStartClicked3();

    void onButton1Clicked();
    void onMinerTriggered();
    void keyPressEvent(QKeyEvent *event);
    void onConveyorTriggered();
    void onCutterTriggered();
    void onBinTriggered();
    void onSpinnerTriggered();
    void reinforcement();
    void saveFile();

    // void toggleMessage() {
    //     if (messageWidget->isVisible()) {
    //         messageWidget->hide();
    //     } else {
    //         messageWidget->show();
    //     }
    // }


};
#endif // MAINWINDOW_H
