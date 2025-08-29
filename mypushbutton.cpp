#include "mypushbutton.h"
#include "QDebug"
#include "QPropertyAnimation"

// MyPushButton::MyPushButton(QWidget *parent)
//     : QPushButton{parent}
// {}


void MyPushButton::setButtonImage(const QString &imagePath)
{
    QPixmap pix;
    bool ret = pix.load(imagePath);
    if(!ret)
    {
        qDebug() << "图片加载失败";
        return;
    }
    //设置图片固定大小
    setFixedSize(pix.width(),pix.height());
    //设置不规则图片样式
    this->setStyleSheet("QPushButton{border:0px;}");
    //设置图标
    this->setIcon(pix);
    //设置图标大小
    this->setIconSize(QSize(pix.width(),pix.height()));

}

MyPushButton::MyPushButton(QString noramalImg, QString pressImg)
{
    this->normalImgPath = noramalImg;
    this->pressImgPath = pressImg;
    setButtonImage(noramalImg);
}


void MyPushButton::zoom(MyPushButton::zoomType pos)
{
    //创建动态对象
    QPropertyAnimation *animation = new QPropertyAnimation(this,"geometry");
    //设置动画间隔
    animation->setDuration(200);
    if(pos == DOWN)
    {
        //起始位置
        animation->setStartValue(QRect(this->x(),this->y(),this->width(),this->height()));
        //结束位置
        animation->setEndValue(QRect(this->x(),this->y()+5,this->width(),this->height()));
    }
    else if(pos == UP)
    {
        //起始位置
        animation->setStartValue(QRect(this->x(),this->y()+5,this->width(),this->height()));
        //结束位置
        animation->setEndValue(QRect(this->x(),this->y(),this->width(),this->height()));
    }
    //设置弹跳曲线
    animation->setEasingCurve(QEasingCurve::OutBounce);
    //执行动画
    animation->start();
}


void MyPushButton::mousePressEvent(QMouseEvent *e)
{
    if(this->pressImgPath != "")
    {
        setButtonImage(this->pressImgPath);
    }
    return QPushButton::mousePressEvent(e);
}


void MyPushButton::mouseReleaseEvent(QMouseEvent *e)
{
    if(this->pressImgPath != "")
    {
        setButtonImage(this->normalImgPath);
    }
    return QPushButton::mouseReleaseEvent(e);
}
