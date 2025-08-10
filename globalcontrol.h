#ifndef GLOBALCONTROL_H
#define GLOBALCONTROL_H

#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QApplication>
#include <QWidget>
#include <QPushButton>
#include <QIcon>
#include <QTimer>

class GlobalControl : public QWidget
{
    Q_OBJECT
public:
    explicit GlobalControl(QWidget *parent = nullptr);

    static int passNum;
    static int goldnum1;
    static int eachPrice;
    static int centerX;
    static int centerY;
    static int centerSize;
    static int mineA;
    static int mineB;
    static int mineC;
    static int mineD;
    static int mineCircleSize;
    static int mineSquareSize1;
    static int mineSquareSize2;

    QTimer *refresh=new QTimer(this);
    void updateLabel();
    void onEachMuchClicked();
    void onCenterBiggerClicked();
    void onMineBiggerClicked();

    QLabel* label1;
    QVBoxLayout *layout;
    QPushButton *eachMuch;
    QPushButton *centerBigger;
    QPushButton *mineBigger;
signals:
};





#endif // GLOBALCONTROL_H
