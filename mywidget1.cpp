#include "mywidget1.h"


mywidget1::mywidget1(QWidget *parent)
    : QWidget{parent}
{
    memset(direction,5,sizeof(direction));

    scene->setSceneRect(0,0,990,660);
    view->setStyleSheet("background-color: transparent;");
    QGraphicsRectItem *rectItem = scene->addRect(0, 0, scene->width(), scene->height());
    rectItem->setPen(QPen(Qt::black)); // 设置矩形的边框颜色
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(view);
    layout->setContentsMargins(0,0,0,0);
    layout->setSpacing(0);
    setLayout(layout);

    timeUpdate();//时钟
}

void mywidget1::timeUpdate(){

    timerM->setInterval(localW1->conveyorCircle);
    timerM->start();
    connect(timerM,&QTimer::timeout,this,&mywidget1::move);
    connect(timerM,&QTimer::timeout,this,&mywidget1::win);
    connect(timerM,&QTimer::timeout,this,&mywidget1::generateAndMove);
    connect(timerM,&QTimer::timeout,this,&mywidget1::cutting);
}

void mywidget1::paintEvent(QPaintEvent *){
    QPainter painter(this);

    QPixmap background(":/picture1.jpg");
    QPixmap scaledBackground=background.scaled(this->size(),Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
    painter.setOpacity(0.5);
    painter.drawPixmap(0,0,scaledBackground);
    painter.setOpacity(1.0);

    //绘制网格
    QPen pen(Qt::SolidLine);
    pen.setColor(Qt::black);
    pen.setWidthF(0.1);
    painter.setPen(pen);
    // 在整个控件范围内每隔30个单位绘制水平和垂直线
    for (int i = 0; i <= width(); i += 30) {
        painter.drawLine(i, 0, i, height()-30); // 水平线
    }
    for (int i = 0; i <= height()-30; i += 30) {
        painter.drawLine(0, i, width(), i); // 垂直线
    }

    if(gold1.passNum==1||gold1.passNum==3){
        //交付中心
        QPixmap center=QPixmap(centerName);
        QPixmap scale=center.scaled(gold1.centerSize*30,gold1.centerSize*30,Qt::KeepAspectRatioByExpanding,Qt::SmoothTransformation);
        painter.drawPixmap(30*gold1.centerX,30*gold1.centerY,scale);

        QFont font("Arial", 16); // 设置字体为Arial，大小为12
        painter.setFont(font);
        painter.setPen(Qt::black); // 设置文本颜色为黑色
        QRect rect1(570, 170, 60, 30); // 定义一个矩形区域
        painter.drawText(rect1, Qt::AlignCenter, str1);
        QRect rect2(570,150,60,30);
        painter.drawText(rect2,Qt::AlignCenter, str2);
    }

    else if(gold1.passNum==2){
        QPixmap center=QPixmap(":/img/center2.0.png");
        QPixmap scale=center.scaled(gold1.centerSize*30,gold1.centerSize*30,Qt::KeepAspectRatioByExpanding,Qt::SmoothTransformation);
        painter.drawPixmap(30*gold1.centerX,30*gold1.centerY,scale);

        QFont font("Arial", 18); // 设置字体为Arial，大小为12
        painter.setFont(font);
        painter.setPen(Qt::black); // 设置文本颜色为黑色
        QRect rect1(590, 160, 60, 30); // 定义一个矩形区域
        painter.drawText(rect1, Qt::AlignCenter, str3);
    }

    QRect rect3(750,30,150,30);
    painter.drawText(rect3,Qt::AlignCenter,"MONEY:"+QString::number(gold1.goldnum1));

    for(int i=gold1.centerX;i<gold1.centerSize+gold1.centerX;i++){
        for(int j=gold1.centerY;j<gold1.centerSize+gold1.centerY;j++){
            state[i][j]=-1;
        }
    }


    //圆形矿
    int a=gold1.mineA,b=gold1.mineB,circleSize=gold1.mineCircleSize;
    for(int i=a;i<a+circleSize;i=i+30){
        for(int j=b;j<b+circleSize;j=j+30){
            QPixmap circle(":/img/circle.png");
            painter.drawPixmap(i, j, 30, 30, circle);
            haveMine[i/30][j/30]=1;
        }
    }

    //方形矿
    int c=gold1.mineC,d=gold1.mineD,squareSize1=gold1.mineSquareSize1,squareSize2=gold1.mineSquareSize2;
    for(int i=c;i<c+squareSize1;i=i+30){
        for(int j=d;j<d+squareSize2;j=j+30){
            QPixmap square(":/img/rectangle.png");
            painter.drawPixmap(i, j, 30, 30, square);
            haveMine[i/30][j/30]=2;
        }
    }
}

void mywidget1::mousePressEvent(QMouseEvent *event){
    QPoint clickPos=event->pos();
    gridX=clickPos.x()/gridSize;
    gridY=clickPos.y()/gridSize;
    QPoint gridCenter(gridX *gridSize+gridSize/2,gridY*gridSize+gridSize/2);
    QCursor::setPos(mapToGlobal(gridCenter));
    if(event->button()==Qt::LeftButton){
        leftPress();
    }
    else if(event->button()==Qt::RightButton){
        rightPress();
    }
}

void mywidget1::leftPress(){
    if(get==1&&gridX<33&&gridY<18){
        switch(cursor){
        case 1:
            if(state[gridX][gridY]==0){
                putImage();
            }
            break;
        case 2:
            if(state[gridX][gridY]==0){
                putImage();
            }
            break;
        case 3:
            if(state[gridX][gridY]==0||state[gridX][gridY]==1){
                putImage();
            }
            break;
        case 4:
            if(state[gridX][gridY]==0||state[gridX][gridY]==1){
                putImage();
            }
            break;
        case 5:
            if(state[gridX][gridY]==0||state[gridX][gridY]==1){
                putImage();
            }

        default:std::cout << "Invalid." << std::endl;
        }
    }
}

void mywidget1::rightPress(){
    if(get==0&&gridX<33&&gridY<18){
        switch(state[gridX][gridY]){
        case 1:
            clearBar();
            break;
        case 2:
            clearBar();
            break;
        default:std::cout << "Invalid." << std::endl;
        }

        switch(upState[gridX][gridY]){
        case 3:
            clearBar();
            break;
        case 4:
            clearBar();
            break;
        case 5:
            clearBar();
        default:std::cout <<"Invalid." << std::endl;
        }
    }
}

void mywidget1::recover(){
    QPixmap iconPixmap;
    QPixmap newPixmap;

    QPixmap rotatedPixmap;
    QGraphicsPixmapItem *pixmapItem;
    str1=QString::number(count1);
    str2=QString::number(count2);
    str3=QString::number(count3);
    update();

    for(int i=0;i<33;i++){
        for(int j=0;j<18;j++){
            if(state[i][j]==1||state[i][j]==2){
                iconPixmap=images[state[i][j]-1];
                newPixmap=iconPixmap.scaled(gridSize, gridSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
                QTransform transform;
                transform.rotate(90*direction[i][j]);
                rotatedPixmap=newPixmap.transformed(transform);
                pixmapItem=new QGraphicsPixmapItem(rotatedPixmap);
                pixmapItem->setZValue(10);
                pixmapItem->setPos(i*gridSize,j*gridSize);
                scene->addItem(pixmapItem);
            }
            if(upState[i][j]==3){
                iconPixmap=images[upState[i][j]-1];
                newPixmap=iconPixmap.scaled(2*gridSize, gridSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
                QTransform transform;
                transform.rotate(90*directionCutter[i][j]);
                rotatedPixmap=newPixmap.transformed(transform);
                pixmapItem=new QGraphicsPixmapItem(rotatedPixmap);
                pixmapItem->setZValue(30);
                if(directionCutter[i][j]==0||directionCutter[i][j]==1){
                    pixmapItem->setPos(i*gridSize,j*gridSize);
                }
                else if(directionCutter[i][j]==2){
                    pixmapItem->setPos((i-1)*gridSize,j*gridSize);
                }
                else if(directionCutter[i][j]==3){
                    pixmapItem->setPos(i*gridSize,(j-1)*gridSize);
                }
                scene->addItem(pixmapItem);
            }
            if(upState[i][j]==4){
                iconPixmap=images[upState[i][j]-1];
                newPixmap=iconPixmap.scaled(gridSize, gridSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
                QTransform transform;
                transform.rotate(90*direction[i][j]);
                rotatedPixmap=newPixmap.transformed(transform);
                pixmapItem=new QGraphicsPixmapItem(rotatedPixmap);
                pixmapItem->setZValue(10);
                pixmapItem->setPos(i*gridSize,j*gridSize);
                scene->addItem(pixmapItem);
            }
        }
    }

    foreach(movingLabel each,data){
        QLabel *label=new QLabel;
        QPixmap pixmap=QPixmap(each.image);
        pixmap=pixmap.scaled(gridSize-4,gridSize,Qt::KeepAspectRatio,Qt::SmoothTransformation);
        label->setPixmap(pixmap);
        label->setStyleSheet("QLabel { background-color: transparent;}");
        QGraphicsProxyWidget *proxy=scene->addWidget(label);
        proxy->setZValue(20);
        proxy->setPos(each.x*gridSize+2,each.y*gridSize+2);
        labels.append(proxy);
        MyPair pair;
        pair.orientation=0;
        if(each.image==":/img/circle.png") pair.shape=1;
        else if(each.image=="/img/rectangle.png") pair.shape=2;
        labelsProperty.append(pair);
    }
    foreach(movingLabel each,simiData){
        QLabel *label=new QLabel;
        QPixmap pixmap=QPixmap(each.image);
        pixmap=pixmap.scaled(gridSize-4,gridSize,Qt::KeepAspectRatio,Qt::SmoothTransformation);
        QTransform transform;
        transform.rotate(90*each.direction);
        pixmap=pixmap.transformed(transform);
        label->setPixmap(pixmap);
        label->setStyleSheet("QLabel { background-color: transparent;}");
        QGraphicsProxyWidget *proxy=scene->addWidget(label);
        proxy->setZValue(20);
        proxy->setPos(each.x*gridSize+2,each.y*gridSize+2);
        bars.append(proxy);
        MyPair pair;
        pair.orientation=each.direction;
        pair.canGo=1;
        if(each.image==":/img/left_rectangle.png") pair.shape=3;
        else if(each.image==":/img/right_rectangle.png") pair.shape=4;
        barsProperty.append(pair);
    }

}

void mywidget1::putImage(){
    QPixmap iconPixmap=images[cursor-1];
    QPixmap newPixmap;
    if(cursor==3){
        newPixmap = iconPixmap.scaled(2*gridSize, gridSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    }
    else{
        newPixmap= iconPixmap.scaled(gridSize, gridSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    }
    QTransform transform;
    transform.rotate(90*cursorDirection);
    QPixmap rotatedPixmap=newPixmap.transformed(transform);
    QGraphicsPixmapItem *pixmapItem = new QGraphicsPixmapItem(rotatedPixmap);
    if(cursor==3||cursor==5) pixmapItem->setZValue(30);
    else pixmapItem->setZValue(10);
    pixmapItem->setPos(gridX *gridSize,gridY*gridSize); // x和y是图标在场景中的位置坐标

    // 你的QGraphicsScene对象scene
    scene->addItem(pixmapItem);

    if(cursor<=2) state[gridX][gridY]=cursor;
    else if(cursor==4||cursor==5) upState[gridX][gridY]=cursor;
    else if(cursor==3) {
        if(cursorDirection==2) upState[gridX+1][gridY]=cursor;
        else if(cursorDirection==3) {upState[gridX][gridY+1]=cursor;}
        else upState[gridX][gridY]=cursor;
    }
    if(cursor!=3){
        direction[gridX][gridY]=cursorDirection;
    }
    else{
        if(cursorDirection==0){
            directionCutter[gridX][gridY]=cursorDirection;
            directionCutter[gridX+1][gridY]=-4;
        }
        else if(cursorDirection==1){
            directionCutter[gridX][gridY]=cursorDirection;
            directionCutter[gridX][gridY+1]=-3;
        }
        else if(cursorDirection==2){
            directionCutter[gridX+1][gridY]=cursorDirection;
            directionCutter[gridX][gridY]=-2;
        }
        else if(cursorDirection==3){
            directionCutter[gridX][gridY+1]=cursorDirection;
            directionCutter[gridX][gridY]=-1;
        }
    }
    //get--;
    //cursor=0;
    //cursorDirection=0;
    //QApplication::setOverrideCursor(Qt::ArrowCursor);//消掉四行后可以连续放置
}

void mywidget1::clearBar(){
    //if(state[gridX][gridY]==3)rectClear.setRect(gridX *gridSize, gridY*gridSize, 2*gridSize, gridSize);
    rectClear.setRect(gridX *gridSize, gridY*gridSize, gridSize, gridSize);
    if(upState[gridX][gridY]==3){
        if(directionCutter[gridX][gridY]==0) rectClear.setRect(gridX *gridSize, gridY*gridSize, 2*gridSize, gridSize);
        else if(directionCutter[gridX][gridY]==1) rectClear.setRect(gridX *gridSize, gridY*gridSize, gridSize, 2*gridSize);
        else if(directionCutter[gridX][gridY]==2) rectClear.setRect((gridX-1) *gridSize, gridY*gridSize, 2*gridSize, gridSize);
        else if(directionCutter[gridX][gridY]==3) {rectClear.setRect(gridX *gridSize, (gridY-1)*gridSize, gridSize, 2*gridSize);}
    }
    QList<QGraphicsItem *> items = scene->items(rectClear);
    for (QGraphicsItem *item : items) {
        if (item->type() == QGraphicsProxyWidget::Type) {
            int index=labels.indexOf(item);
            if(index>=0){
                //labelsProperty.removeAt(index);
                //labels.removeOne(item);
                scene->removeItem(item); // 从场景中移除代理小部件
                delete item; // 删除代理小部件对象
                item=nullptr;

                data[index].proxy=nullptr;
                data[index].image="\0";
            }
            else{
                index=bars.indexOf(item);
                if(index>=0){
                    //barsProperty.removeAt(index);
                    //bars.removeOne(item);
                    scene->removeItem(item); // 从场景中移除代理小部件
                    delete item; // 删除代理小部件对象
                    item=nullptr;
                }
            }

        }
    }

    items=scene->items(rectClear,Qt::IntersectsItemShape);
    foreach(QGraphicsItem *item,items){
        scene->removeItem(item);
    }
    state[gridX][gridY]=0;
    upState[gridX][gridY]=0;
}

void mywidget1::generateAndMove(){
    qDebug()<<"generate"<<localW1->generateMode;
    if(GenerateFlag%localW1->generateMode==0){
        //qDebug()<<GenerateFlag%localW1->generateMode;
        for(int i=0;i<33;i++){
            for(int j=0;j<18;j++){
                if(haveMine[i][j]!=0&&state[i][j]==2){//有矿和开采器
                    switch(haveMine[i][j]){
                    case 1:
                        generate(i,j,haveMine[i][j]);//注意mine的形状要匹配
                        break;
                    case 2:
                        generate(i,j,haveMine[i][j]);
                        break;
                    default:;
                    }
                }
            }
        }
    }
    GenerateFlag++;
}

int mywidget1::goOut(int i,int j){
    int flag=0;
    if(direction[i][j]==0&&state[i][j-1]==1&&direction[i][j-1]!=2) flag=1;
    else if(direction[i][j]==1&&state[i+1][j]==1&&direction[i+1][j]!=3) flag=2;
    else if(direction[i][j]==2&&state[i][j+1]==1&&direction[i][j+1]!=0) flag=3;
    else if(direction[i][j]==3&&state[i-1][j]==1&&direction[i-1][j]!=1) flag=4;
    else if(directionCutter[i][j]<0) flag=directionCutter[i][j];

    return flag;
}

void mywidget1::generate(int i,int j,int p){
    int pass=goOut(i,j);
    if(pass!=0){
        QLabel *label=new QLabel;
        QPixmap pixmap=mineImage[p-1];
        pixmap = pixmap.scaled(gridSize-4,gridSize-4, Qt::KeepAspectRatio, Qt::SmoothTransformation);// ///////////////////////////////
        label->setPixmap(pixmap);
        label->setStyleSheet("QLabel { background-color: transparent; }");

        QGraphicsProxyWidget *proxy=scene->addWidget(label);
        proxy->setZValue(20);
        proxy->setPos(i*gridSize+2,j*gridSize+2);// ////////////////////////////////////////////////////////////////////////////////////
        labels.append(proxy);
        MyPair pair;
        pair.orientation=0;
        pair.shape=p;
        labelsProperty.append(pair);
        movingLabel it;
        if(p==1) it.image=":/img/circle.png";
        else if(p==2) it.image=":/img/rectangle.png";
        it.label=label;
        it.type=pixmap;
        it.x=i;
        it.y=j;
        it.direction=0;
        data.append(it);
    }
}

bool mywidget1::inCenter(int x,int y){
    if(x>=gold1.centerX&&x<gold1.centerX+gold1.centerSize&&y>=gold1.centerY&&y<gold1.centerY+gold1.centerSize) return true;
    else return false;
}

bool mywidget1::border(int x,int y){
    if(direction[x][y]==0&&inCenter(x,y-1)) return true;
    else if(direction[x][y]==1&&inCenter(x+1,y)) return true;
    else if(direction[x][y]==2&&inCenter(x,y+1)) return true;
    else if(direction[x][y]==3&&inCenter(x-1,y)) return true;
    else return false;
}

void mywidget1::move(){
    qDebug()<<"localW1->conveyorCircle:"<<localW1->conveyorCircle;
    timerM->setInterval(localW1->conveyorCircle); //                        ******************
    timerM->start();
    for(auto& item:labels){
        if(item==nullptr) continue;
        QPointF eachItem=item->pos();

        int x=eachItem.x()/gridSize;
        int y=eachItem.y()/gridSize;

        if(state[x][y]==1||state[x][y]==2){
            int index=labels.indexOf(item);
            data[index].x=x;
            data[index].y=y;

            int deltaX=0;
            int deltaY=0;
            int pass=goOut(x,y);
            if(pass==1) {
                deltaY=-gridSize;
            }
            else if(pass==2){
                deltaX=gridSize;
            }
            else if(pass==3){
                deltaY=gridSize;
            }
            else if(pass==4){
                deltaX=-gridSize;
            }

            QPropertyAnimation *animation=new QPropertyAnimation(item,"pos");
            animation->setDuration(localW1->conveyorCircle); // 动画持续3秒
            animation->setStartValue(item->pos());
            animation->setEndValue(item->pos()+QPoint(deltaX,deltaY));
            animation->start();
        }
        if(state[x][y]==1){
            int index=labels.indexOf(item);
            if(index==-1) continue;

            if(border(x,y)){
                if(labelsProperty[index].shape==1){
                    count1++;
                    gold1.goldnum1+=gold1.eachPrice;
                }
                else if(labelsProperty[index].shape==2) {count2++;gold1.goldnum1+=gold1.eachPrice;}
                //labelsProperty.removeAt(index);
                scene->removeItem(item);
                //labels.removeOne(item);
                delete item;
                item=nullptr;

                data[index].proxy=nullptr;
                data[index].image="\0";

                str1=QString::number(count1);
                str2=QString::number(count2);
                str3=QString::number(count3);
                update();
            }
        }

    }

    for(auto& half:bars){
        if(half==nullptr) continue;
        int index=bars.indexOf(half);
        if(index==-1) continue;
        QPointF halfItem=half->pos();// ///////////////////////////////////////////////////////////////////
        int x=halfItem.x()/gridSize;
        int y=halfItem.y()/gridSize;

        if(state[x][y]==1){
            int deltaX=0;
            int deltaY=0;
            int pass=goOut(x,y);

            switch(pass){
            case 1:
                if(upState[x][y]!=3) deltaY=-gridSize;
                else if(upState[x+1][y-1]==4&&barsProperty[index].canGo%localW1->cutterMode==0) {
                    deltaY=-gridSize;
                }
                barsProperty[index].canGo++;
                break;
            case 2:
                if(upState[x][y]!=3) deltaX=gridSize;
                else if(upState[x+1][y+1]==4&&barsProperty[index].canGo%localW1->cutterMode==0){
                    deltaX=gridSize;
                }
                barsProperty[index].canGo++;
                break;
            case 3:
                if(upState[x][y]!=3) deltaY=gridSize;
                else if(upState[x-1][y+1]==4&&barsProperty[index].canGo%localW1->cutterMode==0){
                    deltaY=gridSize;
                }
                barsProperty[index].canGo++;
                break;
            case 4:
                if(upState[x][y]!=3) deltaX=-gridSize;
                else if(upState[x-1][y-1]==4&&barsProperty[index].canGo%localW1->cutterMode==0){
                    deltaX=-gridSize;
                }
                barsProperty[index].canGo++;
                break;
            }

            QPropertyAnimation *animation=new QPropertyAnimation(half,"pos");
            animation->setDuration(localW1->conveyorCircle); // 动画持续3秒
            animation->setStartValue(half->pos());
            animation->setEndValue(half->pos()+QPoint(deltaX,deltaY));
            animation->start();
        }
        else{
            int pass=goOut(x,y);qDebug()<<pass<<upState[x+1][y];

            if(pass==-4&&upState[x][y-1]==4){
                //clearBlock=1;
                qDebug()<<"b";
                QPropertyAnimation *animation;
                animation=new QPropertyAnimation(half,"pos");
                animation->setDuration(500);
                animation->setStartValue(half->pos());
                animation->setEndValue(half->pos()+QPoint(0,-15));
                animation->start();
                binClear(half);
            }
            else if(pass==-3&&upState[x+1][y]==4){
                qDebug()<<"a";
                QPropertyAnimation *animation;
                animation=new QPropertyAnimation(half,"pos");
                animation->setDuration(500);
                animation->setStartValue(half->pos());
                animation->setEndValue(half->pos()+QPoint(15,0));
                animation->start();
                binClear(half);
            }
            else if(pass==-2&&upState[x][y+1]==4){
                qDebug()<<"c";
                QPropertyAnimation *animation;
                animation=new QPropertyAnimation(half,"pos");
                animation->setDuration(500);
                animation->setStartValue(half->pos());
                animation->setEndValue(half->pos()+QPoint(0,15));
                animation->start();
                binClear(half);
            }
            else if(pass==-1&&upState[x-1][y]==4){
                QPropertyAnimation *animation;
                animation=new QPropertyAnimation(half,"pos");
                animation->setDuration(500);
                animation->setStartValue(half->pos());
                animation->setEndValue(half->pos()+QPoint(-15,0));
                animation->start();
                binClear(half);
            }
        }

        if(state[x][y]==1){
            int index=bars.indexOf(half);
            if(index==-1) continue;

            if(border(x,y)){
                if(barsProperty[index].shape==3&&barsProperty[index].orientation==1){
                    count3++;
                    gold1.goldnum1+=gold1.eachPrice;
                }
                else if(barsProperty[index].shape==4&&barsProperty[index].orientation==3) {count3++;gold1.goldnum1+=gold1.eachPrice;}
                //labelsProperty.removeAt(index);
                scene->removeItem(half);
                //labels.removeOne(item);
                delete half;
                half=nullptr;

                simiData[index].proxy=nullptr;
                simiData[index].image="\0";

                str1=QString::number(count1);
                str2=QString::number(count2);
                str3=QString::number(count3);
                update();
            }
        }
    }
}

void mywidget1::binClear(QGraphicsProxyWidget *half){
    int index=bars.indexOf(half);
    if(index>=0){
        barsProperty.removeAt(index);
        bars.removeOne(half);
        scene->removeItem(half); // 从场景中移除代理小部件
        delete half; // 删除代理小部件对象
        half=nullptr;
    }
}


void mywidget1::spinning(){
    for(auto& half:bars){
        if(half==nullptr) continue;
        int index=bars.indexOf(half);
        if(index!=-1){
            QPointF eachItem=half->pos();
            int x=eachItem.x()/gridSize;
            int y=eachItem.y()/gridSize;
            if(upState[x][y]==5){
                QLabel *label=new QLabel;
                QPixmap pixmap=mineImage[barsProperty[index].shape-1];
                pixmap=pixmap.scaled(gridSize-4,gridSize-4,Qt::KeepAspectRatio,Qt::SmoothTransformation);
                QTransform transform;
                transform.rotate(90*direction[x][y]+1);
                pixmap=pixmap.transformed(transform);
                label->setPixmap(pixmap);
                label->setStyleSheet("QLabel{background-color:transparent;}");
                QGraphicsProxyWidget *proxy=scene->addWidget(label);
                //qDebug()<<"here";
                proxy->setZValue(20);
                proxy->setPos(x*gridSize+2,y*gridSize+2);
                bars.append(proxy);
                MyPair pair;
                pair.orientation=direction[x][y]+1;
                pair.shape=barsProperty[index].shape;
                barsProperty.append(pair);

                scene->removeItem(half);
                delete half;
                half=nullptr;
            }
        }
    }
}

void mywidget1::cutting(){

    for(auto& item:labels){
        if(item==nullptr) continue;
        int index=labels.indexOf(item);
        if(index!=-1){
            if(labelsProperty[index].shape==1) continue;
            QPointF eachItem=item->pos();// //////////////////////////////////////////////////////////////////////////////////////
            int x=eachItem.x()/gridSize;
            int y=eachItem.y()/gridSize;
            //qDebug()<<upState[x][y]<<direction[x][y]<<directionCutter[x][y];
            if(upState[x][y]==3&&direction[x][y]==directionCutter[x][y]){
                qDebug()<<"in";
                QLabel *label1=new QLabel;
                QPixmap pixmap1=mineImage[2];
                pixmap1=pixmap1.scaled(gridSize-4,gridSize-4,Qt::KeepAspectRatio,Qt::SmoothTransformation);

                QLabel *label2=new QLabel;
                QPixmap pixmap2=mineImage[3];
                pixmap2=pixmap2.scaled(gridSize-4,gridSize-4,Qt::KeepAspectRatio,Qt::SmoothTransformation);

                QTransform transform;
                transform.rotate(90*direction[x][y]);

                QPixmap rotatedPixmap1=pixmap1.transformed(transform);
                label1->setPixmap(rotatedPixmap1);
                label1->setStyleSheet("QLabel{background-color:transparent;}");
                QPixmap rotatedPixmap2=pixmap2.transformed(transform);
                label2->setPixmap(rotatedPixmap2);
                label2->setStyleSheet("QLabel{background-color:transparent;}");

                QGraphicsProxyWidget *proxy1=scene->addWidget(label1);
                proxy1->setZValue(20);
                proxy1->setPos(x*gridSize+2,y*gridSize+2);
                bars.append(proxy1);
                MyPair pair1;
                pair1.orientation=direction[x][y];
                pair1.shape=3;
                pair1.canGo=1;

                QGraphicsProxyWidget *proxy2=scene->addWidget(label2);
                proxy2->setZValue(20);
                int x2,y2;
                if(direction[x][y]==0){x2=x+1;y2=y;}
                else if(direction[x][y]==1){x2=x; y2=y+1;}
                else if(direction[x][y]==2){x2=x-1;y2=y;}
                else if(direction[x][y]==3){x2=x;y2=y-1;}
                proxy2->setPos(x2*gridSize+2,y2*gridSize+2);

                bars.append(proxy2);
                MyPair pair2;
                pair2.orientation=direction[x][y];
                pair2.shape=4;
                pair2.canGo=1;
                barsProperty.append(pair1);
                barsProperty.append(pair2);

                //删去原有的整块
                //labelsProperty.removeAt(index);
                scene->removeItem(item);
                //labels.removeOne(item);
                delete item;
                item=nullptr;
                data[index].proxy=nullptr;
                data[index].image="\0";

                movingLabel it1,it2;
                it1.image=":/img/left_rectangle.png";
                it2.image=":/img/right_rectangle.png";
                it1.label=label1;
                it2.label=label2;
                it1.type=pixmap1;
                it2.type=pixmap2;
                it1.x=x;
                it1.y=y;
                it2.x=x2;
                it2.y=y2;
                it1.direction=direction[x][y];
                it2.direction=direction[x][y];
                simiData.append(it1);
                simiData.append(it2);
            }
        }
    }

}

void mywidget1::localReinforce(){

}

void mywidget1::win(){

    if(count1>=10&&gold1.passNum==1&&count2>=5){//count1>=10&&
        //结束时局部强化归0
        timerG->stop();
        timerM->stop();
        timerCutting->stop();
        // localW1->conveyorIndex=0;
        // localW1->conveyorCircle=localW1->timeArray1[0];
        // localW1->minerIndex=0;
        // localW1->minerCircle=localW1->timeArray2[0];
        // localW1->cutterIndex=0;
        // localW1->cutterCircle=localW1->timeArray3[0];

        gold1.passNum++;

        s1.raise();
        s1.show();
        //this->close();
    }
    else if(gold1.passNum==2&&count3>=10){
        timerG->stop();
        timerM->stop();
        timerCutting->stop();


        gold1.passNum++;
        s1.raise();
        s1.show();
    }
    else if(count1>=10&&gold1.passNum==3&&count2>=5){
        timerG->stop();
        timerM->stop();
        timerCutting->stop();


        s1.raise();
        s1.show();
    }
}





