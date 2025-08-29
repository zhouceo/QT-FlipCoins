#include "mycoin.h"

// MyCoin::MyCoin(QWidget *parent)
//     : QWidget{parent}
// {}

MyCoin::MyCoin(QString btnImg)
{
    QPixmap pix;
    //加载图片
    bool ret = pix.load(btnImg);
    if(!ret)
    {
        QString str = QString("图片 %1 加载失败").arg(btnImg);
        qDebug() << str;
        return ;
    }
    //设置图片固定大小
    this->setFixedSize(pix.width(),pix.height());
    //设置图片风格
    this->setStyleSheet("QPushButton{border:0px;}");
    //设置图片
    this->setIcon(pix);
    //设置图标的大小
    this->setIconSize(QSize(pix.width(),pix.height()));

    timer1 = new QTimer;
    timer2 = new QTimer;
    //监听正面翻转反面的信号，并且翻转金币
    connect(timer1,&QTimer::timeout,[=](){
        QPixmap pix;
        QString coinStr = QString(":/res/Coin000%1.png").arg(this->min++);
        pix.load(coinStr);
        //设置图片固定大小
        this->setFixedSize(pix.width(),pix.height());
        //设置图片风格
        this->setStyleSheet("QPushButton{border:0px;}");
        //设置图片
        this->setIcon(pix);
        //设置图标的大小
        this->setIconSize(QSize(pix.width(),pix.height()));
        //判断，如果翻完了，将min置为1
        if(this->min > this->max)
        {
            this->min = 1;
            isAnimation = false;
            timer1->stop();
        }
    });
    //监听反面翻转正面的信号，并且翻转金币
    connect(timer2,&QTimer::timeout,[=](){
        QPixmap pix;
        QString coinStr = QString(":/res/Coin000%1.png").arg(this->max--);
        pix.load(coinStr);
        //设置图片固定大小
        this->setFixedSize(pix.width(),pix.height());
        //设置图片风格
        this->setStyleSheet("QPushButton{border:0px;}");
        //设置图片
        this->setIcon(pix);
        //设置图标的大小
        this->setIconSize(QSize(pix.width(),pix.height()));
        //判断，如果翻完了，将min置为1
        if(this->min > this->max)
        {
            this->max = 8;
            isAnimation = false;
            timer2->stop();
        }
    });
}

void MyCoin::mousePressEvent(QMouseEvent *e)
{
    if (this->isAnimation || this->isWin )
        return;
    else
        QPushButton::mousePressEvent(e);
}

void MyCoin::changeFlag()
{
    if(this->flag)
    {
        timer1->start(30);
        isAnimation = true;
        this->flag = false;//标志位翻转
    }else
    {
        timer2->start(30);
        isAnimation = true;
        this->flag = true;//标志位翻转
    }
}
