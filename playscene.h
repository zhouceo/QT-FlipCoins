#ifndef PLAYSCENE_H
#define PLAYSCENE_H

#include <QMainWindow>
#include "mycoin.h"

class PlayScene : public QMainWindow
{
    Q_OBJECT
public:
    //explicit PlayScene(QWidget *parent = nullptr);

    PlayScene(int levelNum);
    int levelIndex;

    void paintEvent(QPaintEvent *);

    int gameArr[4][4];
    MyCoin *myCoinBtn[4][4];

    bool isWin = false;//判断是否胜利

signals:
    //自定义信号
    void playSenceBack();
};

#endif // PLAYSCENE_H
