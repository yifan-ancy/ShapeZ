#ifndef GRID_H
#define GRID_H

#include <QWidget>
#include <QPainter>
#include <QPushButton>
#include <QGridLayout>

class grid : public QWidget
{
    Q_OBJECT
public:
    explicit grid(QWidget *parent = nullptr);
    // void paintEvent(QPaintEvent *event);
    int x_num=33,y_num=20;


private:
    //int gridSpacing;
    QGridLayout *mygrid;

signals:
};

#endif // GRID_H
