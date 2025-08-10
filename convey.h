#ifndef CONVEY_H
#define CONVEY_H

#include <QWidget>
#include <QLabel>
#include <QPainter>
#include <QTimer>
#include <QMouseEvent>
#include <QTimer>
#include <QPixmap>
#include <QCursor>


class convey : public QWidget
{
    Q_OBJECT
public:
    explicit convey(const QPixmap &pixmap,QWidget *parent = nullptr);

    void paintEvent(QPaintEvent* event);

    void mousePressEvent(QMouseEvent *event);

    void repaint(){
        QWidget::repaint();
    }


private:
    QPixmap originalPixmap;
    QPixmap dragPixmap;
    QPoint dragOffset;
    QPoint lastMousePosition;
    bool isDragging;
    QTimer *timer;

    // int opacity; // 用于淡入淡出效果
public:
    void mouseMoveEvent(QMouseEvent *event)override;

signals:
    void mouseMoving(const QPoint &globalPos);


public slots:




};

#endif // CONVEY_H
