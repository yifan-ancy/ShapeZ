#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <qnamespace.h>
#include <QMenu>
#include <QMessageBox>
#include <QtMultimedia/QMediaPlayer>
#include <QtMultimedia/QAudioOutput>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    resize(990,660);

    home=new mywidget(this);
    this->setCentralWidget(home);

    home1=new mywidget(this);
    home2=new mywidget(this);

    confirm1=new firstpass(this);
    game1=new mywidget1(this);
    game2=new mywidget1(this);
    game3=new mywidget1(this);

    connect(home->start,&QPushButton::clicked,this,&MainWindow::onStartClicked);
    connect(home->saved,&QPushButton::clicked,this,&MainWindow::onSavedClicked);
    connect(home->shop,&QPushButton::clicked,this,&MainWindow::onShopClicked);
    connect(home1->shop,&QPushButton::clicked,this,&MainWindow::onShopClicked);
    connect(home2->shop,&QPushButton::clicked,this,&MainWindow::onShopClicked);
    connect(confirm1->button,&QPushButton::clicked,this,&MainWindow::onButton1Clicked);
    connect(game1->s1.ok,&QPushButton::clicked,this,&MainWindow::backHome);
    connect(game2->s1.ok,&QPushButton::clicked,this,&MainWindow::backHome2);


    connect(home1->start,&QPushButton::clicked,this,&MainWindow::onStartClicked2);
    connect(home2->start,&QPushButton::clicked,this,&MainWindow::onStartClicked3);

    toolBar=this->addToolBar("我的工具栏");
    addToolBar(Qt::BottomToolBarArea, toolBar); // 添加到底部
    toolBar->setFloatable(true);
    toolBar->setIconSize(QSize(50,60));

    QAction *miner=toolBar->addAction(QIcon(":/img/miner.png"),"");
    connect(miner,&QAction::triggered,this,&MainWindow::onMinerTriggered);

    QAction *conveyor=toolBar->addAction(QIcon(":/img/conveyor.png"),"");
    connect(conveyor,&QAction::triggered,this,&MainWindow::onConveyorTriggered);

    QAction *cutter=toolBar->addAction(QIcon(":/cutter_com.png"),"");
    connect(cutter,&QAction::triggered,this,&MainWindow::onCutterTriggered);

    QAction *bin=toolBar->addAction(QIcon(":/img/eraser.png"),"");
    connect(bin,&QAction::triggered,this,&MainWindow::onBinTriggered);

    QAction *localReinforce=toolBar->addAction(QIcon(":/img/upgrader.png"),"");
    connect(localReinforce,&QAction::triggered,this,&MainWindow::reinforcement);


    QAction *save=toolBar->addAction(QIcon(":/img/store.png"),"");
    connect(save,&QAction::triggered,this,&MainWindow::saveFile);
    QAction *spinner=toolBar->addAction(QIcon(":/img/spinner.png")," ");
    connect(spinner,&QAction::triggered,this,&MainWindow::onSpinnerTriggered);

    menuButton=new QToolButton;
    menuButton->setText("游戏指南");
    toolBar->addWidget(menuButton);

    toolBar->setEnabled(false);
    toolBar->setVisible(false);

    QMediaPlayer *music=new QMediaPlayer(this);
    QAudioOutput *audio=new QAudioOutput(this);
    audio->setVolume(0.1);
    music->setSource(QUrl("qrc:/backgroundMusic.mp3"));
    music->setAudioOutput(audio);
    music->play();

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::backHome(){
    game1->hide();
    game1->s1.hide();
    toolBar->setEnabled(false);
    toolBar->setVisible(false);
    home1->start->setText("继续游戏");
    this->setCentralWidget(home1);
    localR->conveyorIndex=0;
    localR->conveyorCircle=localR->timeArray1[0];
    localR->minerIndex=0;
    localR->cutterIndex=0;
    localR->generateMode=3;
    localR->cutterMode=2;
}

void MainWindow::backHome2(){
    game2->hide();
    game2->s1.hide();
    toolBar->setEnabled(false);
    toolBar->setVisible(false);
    home2->start->setText("继续游戏");
    this->setCentralWidget(home2);
    localR->conveyorIndex=0;
    localR->conveyorCircle=localR->timeArray1[0];
    localR->minerIndex=0;
    localR->cutterIndex=0;
    localR->generateMode=3;
    localR->cutterMode=2;
}



void MainWindow::onStartClicked(){
    //切换窗口：把原页面隐藏，把新页面显示
    home->hide();//页面home隐藏未释放
    this->setCentralWidget(confirm1);
    this->show();
}

void MainWindow::onStartClicked2(){

    home1->hide();//页面home隐藏未释放
    toolBar->setEnabled(true);
    toolBar->setVisible(true);

    this->setCentralWidget(game2);
    this->show();
}

void MainWindow::onStartClicked3(){

    home2->hide();//页面home隐藏未释放
    toolBar->setEnabled(true);
    toolBar->setVisible(true);

    this->setCentralWidget(game3);
    this->show();
}

void MainWindow::onShopClicked(){
    if(a.isVisible()){
        a.hide();
    }
    else{
        //a.raise();
        a.show();
    }
}

void MainWindow::onSavedClicked(){
    home->hide();
    bool ok;
    QString filter="Game Files(*.sav);;All Files(*)";
    QString filename=QInputDialog::getText(this,"Load Game","Enter the name of the saved file:",QLineEdit::Normal,"savegame",&ok);
    if(ok&&!filename.isEmpty()){
        QString filePath="D:/SelfCreatingFolder/QtProject/"+filename+".txt";
        QFile file(filePath);
        char skip;
        if(file.open(QIODevice::ReadOnly|QIODevice::Text)){
            QTextStream in(&file);
            //in>>game1->gold1.goldnum1>>skip>>game1->localW1->conveyorCircle>>skip>>game1->localW1->minerCircle>>skip>>game1->localW1->cutterCircle;
            in>>game1->count1>>skip>>game1->count2>>skip>>game1->gridSize>>skip>>game1->xx>>skip>>game1->yy;
            for(int i=0;i<game1->xx;i++){
                for(int j=0;j<game1->yy;j++){

                    in>>game1->state[i][j]>>game1->upState[i][j]>>game1->direction[i][j]>>game1->directionCutter[i][j]>>game1->haveMine[i][j];
                }
            }

            //继续读取，读完后创建Label和工具
            QString jsonText=in.readAll();
            QJsonDocument jsonDoc=QJsonDocument::fromJson(jsonText.toUtf8());
            if(!jsonDoc.isArray()){
                qDebug()<<"JSON document is not an array";
                return;
            }
            QJsonArray jsonArray=jsonDoc.array();
            //if(jsonArray.size()==1){
            for(const QJsonValue &value:jsonArray){
                if(value.isObject()){
                    QJsonObject obj=value.toObject();
                    mywidget1::movingLabel label;
                    label.image=obj["image"].toString();
                    label.x=obj["x"].toInt();
                    label.y=obj["y"].toInt();
                    label.direction=obj["direction"].toInt();
                    game1->data.append(label);
                }
            }
        }
    }
    game1->recover();
    this->setCentralWidget(game1);
    toolBar->setEnabled(true);
    toolBar->setVisible(true);
}

void MainWindow::onButton1Clicked(){
    // game1=new mywidget1(this);
    toolBar->setEnabled(true);
    toolBar->setVisible(true);
    confirm1->hide();
    this->setCentralWidget(game1);
    this->show();
}

void MainWindow::onMinerTriggered(){
    if(a.passNum==1){
        if(game1->cursor!=2){
            game1->get=1;
            game1->cursor=2;
            game1->cursorDirection=0;
            QPixmap originalPixmap=game1->images[1];
            QPixmap scaledPixmap = originalPixmap.scaled(newWidth, newHeight);

            QCursor customCursor(scaledPixmap, 15, 15);
            QApplication::setOverrideCursor(customCursor);
        }
        else if(game1->cursor==2){
            game1->get=0;
            game1->cursor=0;
            game1->cursorDirection=0;
            QApplication::setOverrideCursor(Qt::ArrowCursor);
        }
    }
    else if(a.passNum==2){
        if(game2->cursor!=2){
            game2->get=1;
            game2->cursor=2;
            game2->cursorDirection=0;
            QPixmap originalPixmap=game2->images[1];
            QPixmap scaledPixmap = originalPixmap.scaled(newWidth, newHeight);

            QCursor customCursor(scaledPixmap, 15, 15);
            QApplication::setOverrideCursor(customCursor);
        }
        else if(game2->cursor==2){
            game2->get=0;
            game2->cursor=0;
            game2->cursorDirection=0;
            QApplication::setOverrideCursor(Qt::ArrowCursor);
        }
    }
    else if(a.passNum==3){
        if(game3->cursor!=2){
            game3->get=1;
            game3->cursor=2;
            game3->cursorDirection=0;
            QPixmap originalPixmap=game3->images[1];
            QPixmap scaledPixmap = originalPixmap.scaled(newWidth, newHeight);

            QCursor customCursor(scaledPixmap, 15, 15);
            QApplication::setOverrideCursor(customCursor);
        }
        else if(game3->cursor==2){
            game3->get=0;
            game3->cursor=0;
            game3->cursorDirection=0;
            QApplication::setOverrideCursor(Qt::ArrowCursor);
        }
    }
}

void MainWindow::onConveyorTriggered(){
    if(a.passNum==1){
        if(game1->cursor!=1){
            game1->get=1;
            game1->cursor=1;
            game1->cursorDirection=0;
            QPixmap originalPixmap=game1->images[0];
            QPixmap scaledPixmap = originalPixmap.scaled(newWidth, newHeight);

            QCursor customCursor(scaledPixmap, 15, 15);
            QApplication::setOverrideCursor(customCursor);
        }
        else if(game1->cursor==1){
            game1->get=0;
            game1->cursor=0;
            game1->cursorDirection=0;
            QApplication::setOverrideCursor(Qt::ArrowCursor);
        }
    }
    else if(a.passNum==2){
        if(game2->cursor!=1){
            game2->get=1;
            game2->cursor=1;
            game2->cursorDirection=0;
            QPixmap originalPixmap=game2->images[0];
            QPixmap scaledPixmap = originalPixmap.scaled(newWidth, newHeight);

            QCursor customCursor(scaledPixmap, 15, 15);
            QApplication::setOverrideCursor(customCursor);
        }
        else if(game2->cursor==1){
            game2->get=0;
            game2->cursor=0;
            game2->cursorDirection=0;
            QApplication::setOverrideCursor(Qt::ArrowCursor);
        }
    }
    else if(a.passNum==3){
        if(game3->cursor!=1){
            game3->get=1;
            game3->cursor=1;
            game3->cursorDirection=0;
            QPixmap originalPixmap=game3->images[0];
            QPixmap scaledPixmap = originalPixmap.scaled(newWidth, newHeight);

            QCursor customCursor(scaledPixmap, 15, 15);
            QApplication::setOverrideCursor(customCursor);
        }
        else if(game3->cursor==1){
            game3->get=0;
            game3->cursor=0;
            game3->cursorDirection=0;
            QApplication::setOverrideCursor(Qt::ArrowCursor);
        }
    }
}

void MainWindow::onCutterTriggered(){
    if(a.passNum==1){
        if(game1->cursor!=3){
            game1->get=1;
            game1->cursor=3;
            game1->cursorDirection=0;
            QPixmap originalPixmap=game1->images[2];
            QPixmap scaledPixmap = originalPixmap.scaled(2*newWidth, newHeight);

            QCursor customCursor(scaledPixmap, 15, 15);
            QApplication::setOverrideCursor(customCursor);
        }
        else if(game1->cursor==3){
            game1->get=0;
            game1->cursor=0;
            game1->cursorDirection=0;
            QApplication::setOverrideCursor(Qt::ArrowCursor);
        }
    }
    else if(a.passNum==2){
        if(game2->cursor!=3){
            game2->get=1;
            game2->cursor=3;
            game2->cursorDirection=0;
            QPixmap originalPixmap=game2->images[2];
            QPixmap scaledPixmap = originalPixmap.scaled(2*newWidth, newHeight);

            QCursor customCursor(scaledPixmap, 15, 15);
            QApplication::setOverrideCursor(customCursor);
        }
        else if(game2->cursor==3){
            game2->get=0;
            game2->cursor=0;
            game2->cursorDirection=0;
            QApplication::setOverrideCursor(Qt::ArrowCursor);
        }
    }
    else if(a.passNum==3){
        if(game3->cursor!=3){
            game3->get=1;
            game3->cursor=3;
            game3->cursorDirection=0;
            QPixmap originalPixmap=game3->images[2];
            QPixmap scaledPixmap = originalPixmap.scaled(2*newWidth, newHeight);

            QCursor customCursor(scaledPixmap, 15, 15);
            QApplication::setOverrideCursor(customCursor);
        }
        else if(game3->cursor==3){
            game3->get=0;
            game3->cursor=0;
            game3->cursorDirection=0;
            QApplication::setOverrideCursor(Qt::ArrowCursor);
        }
    }
}

void MainWindow::onBinTriggered(){
    if(a.passNum==1){
        if(game1->cursor!=4){
            game1->get=1;
            game1->cursor=4;
            game1->cursorDirection=0;
            QPixmap originalPixmap=game1->images[3];
            QPixmap scaledPixmap = originalPixmap.scaled(newWidth, newHeight);

            QCursor customCursor(scaledPixmap, 15, 15);
            QApplication::setOverrideCursor(customCursor);
        }
        else if(game1->cursor==4){
            game1->get=0;
            game1->cursor=0;
            game1->cursorDirection=0;
            QApplication::setOverrideCursor(Qt::ArrowCursor);
        }
    }
    else if(a.passNum==2){
        if(game2->cursor!=4){
            game2->get=1;
            game2->cursor=4;
            game2->cursorDirection=0;
            QPixmap originalPixmap=game2->images[3];
            QPixmap scaledPixmap = originalPixmap.scaled(newWidth, newHeight);

            QCursor customCursor(scaledPixmap, 15, 15);
            QApplication::setOverrideCursor(customCursor);
        }
        else if(game2->cursor==4){
            game2->get=0;
            game2->cursor=0;
            game2->cursorDirection=0;
            QApplication::setOverrideCursor(Qt::ArrowCursor);
        }
    }
    else if(a.passNum==3){
        if(game3->cursor!=4){
            game3->get=1;
            game3->cursor=4;
            game3->cursorDirection=0;
            QPixmap originalPixmap=game3->images[3];
            QPixmap scaledPixmap = originalPixmap.scaled(newWidth, newHeight);

            QCursor customCursor(scaledPixmap, 15, 15);
            QApplication::setOverrideCursor(customCursor);
        }
        else if(game3->cursor==4){
            game3->get=0;
            game3->cursor=0;
            game3->cursorDirection=0;
            QApplication::setOverrideCursor(Qt::ArrowCursor);
        }
    }
}

void MainWindow::onSpinnerTriggered(){
    if(a.passNum==1){
        if(game1->cursor!=5){
            game1->get=1;
            game1->cursor=5;
            game1->cursorDirection=0;
            QPixmap originalPixmap=game1->images[4];
            QPixmap scaledPixmap = originalPixmap.scaled(newWidth, newHeight);

            QCursor customCursor(scaledPixmap, 15, 15);
            QApplication::setOverrideCursor(customCursor);
        }
        else if(game1->cursor==5){
            game1->get=0;
            game1->cursor=0;
            game1->cursorDirection=0;
            QApplication::setOverrideCursor(Qt::ArrowCursor);
        }
    }
    else if(a.passNum==2){
        if(game2->cursor!=5){
            game2->get=1;
            game2->cursor=5;
            game2->cursorDirection=0;
            QPixmap originalPixmap=game2->images[4];
            QPixmap scaledPixmap = originalPixmap.scaled(newWidth, newHeight);

            QCursor customCursor(scaledPixmap, 15, 15);
            QApplication::setOverrideCursor(customCursor);
        }
        else if(game2->cursor==5){
            game2->get=0;
            game2->cursor=0;
            game2->cursorDirection=0;
            QApplication::setOverrideCursor(Qt::ArrowCursor);
        }
    }
    else if(a.passNum==3){
        if(game3->cursor!=5){
            game3->get=1;
            game3->cursor=5;
            game3->cursorDirection=0;
            QPixmap originalPixmap=game3->images[4];
            QPixmap scaledPixmap = originalPixmap.scaled(newWidth, newHeight);

            QCursor customCursor(scaledPixmap, 15, 15);
            QApplication::setOverrideCursor(customCursor);
        }
        else if(game3->cursor==5){
            game3->get=0;
            game3->cursor=0;
            game3->cursorDirection=0;
            QApplication::setOverrideCursor(Qt::ArrowCursor);
        }
    }
}

void MainWindow::reinforcement(){
    // move(100,100);
    if(localR->isVisible()){
        localR->hide();
    }
    else{
        localR->updateLabel();
        localR->raise();
        localR->show();
    }

}

void MainWindow::keyPressEvent(QKeyEvent *event){
    if(a.passNum==1){
        if(event->key()==Qt::Key_R){
            if(game1->get!=0){
                game1->cursorDirection++;
                game1->cursorDirection=game1->cursorDirection%4;
                QPixmap originalPixmap=game1->images[game1->cursor-1];
                QPixmap scaledPixmap;
                if(game1->cursor==3){
                    scaledPixmap = originalPixmap.scaled(2*newWidth, newHeight);
                }
                else scaledPixmap = originalPixmap.scaled(newWidth, newHeight);
                QTransform transform;
                transform.rotate(90*game1->cursorDirection);
                QPixmap rotatedPixmap = scaledPixmap.transformed(transform);
                QCursor customCursor(rotatedPixmap, 15, 15);
                QApplication::setOverrideCursor(customCursor);
            }
        }
    }
    else if(a.passNum==2){
        if(event->key()==Qt::Key_R){
            if(game2->get!=0){
                game2->cursorDirection++;
                game2->cursorDirection=game2->cursorDirection%4;
                QPixmap originalPixmap=game2->images[game2->cursor-1];
                QPixmap scaledPixmap;
                if(game2->cursor==3){
                    scaledPixmap = originalPixmap.scaled(2*newWidth, newHeight);
                }
                else scaledPixmap = originalPixmap.scaled(newWidth, newHeight);
                QTransform transform;
                transform.rotate(90*game2->cursorDirection);
                QPixmap rotatedPixmap = scaledPixmap.transformed(transform);
                QCursor customCursor(rotatedPixmap, 15, 15);
                QApplication::setOverrideCursor(customCursor);
            }
        }
    }
    else if(a.passNum==3){
        if(event->key()==Qt::Key_R){
            if(game3->get!=0){
                game3->cursorDirection++;
                game3->cursorDirection=game3->cursorDirection%4;
                QPixmap originalPixmap=game3->images[game3->cursor-1];
                QPixmap scaledPixmap;
                if(game3->cursor==3){
                    scaledPixmap = originalPixmap.scaled(2*newWidth, newHeight);
                }
                else scaledPixmap = originalPixmap.scaled(newWidth, newHeight);
                QTransform transform;
                transform.rotate(90*game3->cursorDirection);
                QPixmap rotatedPixmap = scaledPixmap.transformed(transform);
                QCursor customCursor(rotatedPixmap, 15, 15);
                QApplication::setOverrideCursor(customCursor);
            }
        }
    }
}

void MainWindow::saveFile(){
    QJsonArray jsonArray=game1->listToJsonArray(game1->data);
    QJsonDocument jsonDoc(jsonArray);
    QJsonArray jsonArray1=game1->listToJsonArray(game1->simiData);
    QJsonDocument jsonDoc1(jsonArray1);
    bool ok;
    QString filename=QInputDialog::getText(this,"Save Game","Enter file name:",QLineEdit::Normal,"savegame",&ok);
    if(ok&&!filename.isEmpty()){
        QString path="D:/SelfCreatingFolder/QtProject/";
        QString filePath=path+filename+".txt";
        //文件创建和写入逻辑
        if(!QDir(path).exists()){
            QDir().mkpath(path);
        }
        QFile file(filePath);

        if(file.open(QIODevice::WriteOnly|QIODevice::Text)){
            QTextStream out(&file);
            //游戏存档

            out<<game1->count1<<" "<<game1->count2<<" "<<game1->gridSize<<" ";
            out<<game1->xx<<" "<<game1->yy<<"\n";
            for(int i=0;i<game1->xx;i++){
                for(int j=0;j<game1->yy;j++){
                    out<<game1->state[i][j]<<" "<<game1->upState[i][j]<<" "<<game1->direction[i][j]<<" "<<game1->directionCutter[i][j]<<" "<<game1->haveMine[i][j]<<"\n";
                }
            }
            out<<jsonDoc.toJson(QJsonDocument::Indented);
            //out<<jsonDoc1.toJson(QJsonDocument::Indented);
            file.close();
        }
        else{file.close();}

        QMessageBox::information(this,"Save Successful","Game saved successfully!");
    }
}

