#ifndef MYPUSHBUTTON_H
#define MYPUSHBUTTON_H

#include <QPushButton>

class MyPushButton : public QPushButton
{
    Q_OBJECT
public:
    //explicit MyPushButton(QWidget *parent = nullptr);

    // 参数1：正常情况下按钮显示的图片路径
    // 参数2：按下后按钮显示的图片路径
    MyPushButton(QString noramalImg, QString pressImg = "");

    QString normalImgPath;
    QString pressImgPath;

    enum zoomType {
        DOWN,UP
    };

    void zoom(zoomType pos);
    void setButtonImage(const QString& imagePath);

    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);

signals:
};

#endif // MYPUSHBUTTON_H
