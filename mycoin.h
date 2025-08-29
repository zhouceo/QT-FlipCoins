#ifndef MYCOIN_H
#define MYCOIN_H

#include <QPushButton>
#include "QTimer"

class MyCoin : public QPushButton
{
    Q_OBJECT
public:
    //explicit MyCoin(QWidget *parent = nullptr);
    //参数代表穿入的是金币还是银币
    MyCoin(QString btnImg);

    int xPos;//金币的X坐标
    int yPos;//金币的Y坐标
    int flag;//金币的正反面

    void changeFlag();//改变标志的方法
    QTimer *timer1;//金币翻转的定时器1
    QTimer *timer2;//金币翻转的定时器2
    int min = 1;
    int max = 8;

    bool isAnimation  = false; //做翻转动画的标志

    void mousePressEvent(QMouseEvent *e);

    bool isWin = false;//判断是否胜利


signals:
};

#endif // MYCOIN_H
