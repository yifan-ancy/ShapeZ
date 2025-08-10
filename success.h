#ifndef SUCCESS_H
#define SUCCESS_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

class success : public QWidget
{
    Q_OBJECT
public:
    explicit success(QWidget *parent = nullptr);
    QPushButton *ok;
private:
    QLabel *win;


signals:
};

#endif // SUCCESS_H
