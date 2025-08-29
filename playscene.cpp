#include "playscene.h"
#include "QDebug"
#include "QMenuBar"
#include "QPainter"
#include "mypushbutton.h"
#include "QTimer"
#include "QFont"
#include "QLabel"
#include "mycoin.h"
#include "dataconfig.h"
#include "QSoundEffect"
#include "QPropertyAnimation"

// PlayScene::PlayScene(QWidget *parent)
//     : QMainWindow{parent}
// {}



PlayScene::PlayScene(int levelNum)
{
    QString str = QString("第 %1 关").arg(levelNum);
    this->levelIndex = levelNum;

    //设置固定大小
    this->setFixedSize(320,588);
    //设置图标
    this->setWindowIcon(QIcon(":/res/Coin0001.png"));
    //设置标题
    this->setWindowTitle(str);
    //创建菜单栏
    QMenuBar *bar = menuBar();
    bar->setParent(this);
    //创建菜单
    QMenu *actionBar =  bar->addMenu("操作");
    //创建菜单项
    QAction *quitBar = actionBar->addAction("退出");
    //点击退出实现退出游戏
    connect(quitBar,&QAction::triggered,[=](){
        this->close();
    });

    //返回按钮音效
    QSoundEffect *backSound = new QSoundEffect(this);
    //添加音效资源
    backSound->setSource(QUrl::fromLocalFile(":/res/BackButtonSound.wav"));
    //设置音量（0.0 到 1.0）
    backSound->setVolume(1.0f);


    //翻金币音效
    QSoundEffect *coinSound = new QSoundEffect(this);
    //添加音效资源
    coinSound->setSource(QUrl::fromLocalFile(":/res/ConFlipSound.wav"));
    //设置音量（0.0 到 1.0）
    coinSound->setVolume(1.0f);


    //胜利音效
    QSoundEffect *winSound = new QSoundEffect(this);
    //添加音效资源
    winSound->setSource(QUrl::fromLocalFile(":/res/LevelWinSound.wav"));
    //设置音量（0.0 到 1.0）
    winSound->setVolume(1.0f);

    //创建返回按钮
    MyPushButton *backBtn = new MyPushButton(":/res/BackButton.png",":/res/BackButtonSelected.png");
    backBtn->setParent(this);
    backBtn->move(this->width()-backBtn->width(),this->height()-backBtn->height());
    //按下按钮发出信号
    connect(backBtn,&MyPushButton::clicked,this,[=](){
        //播放返回按钮音效
        backSound->play();

        QTimer::singleShot(300,this,[=](){
            emit this->playSenceBack();
        });
    });
    //创建label标签
    QLabel *label = new QLabel;
    label->setParent(this);
    //设置字体
    QFont font;
    font.setFamily("华文新魏");
    font.setPointSize(20);
    QString fontStr = QString("Level: %1").arg(this->levelIndex);
    //将字体设置到标签控件中
    label->setFont(font);
    //设置文字风格
    label->setStyleSheet("color:black;");
    label->setText(fontStr);
    label->setGeometry(QRect(30, this->height() - 50,120, 50));

    //初始化各个关卡
    dataConfig config;
    for(int i = 0; i < 4; i++)
    {
        for(int j = 0; j < 4; j++)
        {
            gameArr[i][j] = config.mData[this->levelIndex][i][j];
        }
    }

    //胜利图片显示
    QLabel *winLabel = new QLabel;
    QPixmap winPixmap;
    winPixmap.load(":/res/LevelCompletedDialogBg.png");
    winLabel->setGeometry(0,0,winPixmap.width(),winPixmap.height());
    winLabel->setPixmap(winPixmap);
    winLabel->setParent(this);
    winLabel->move(this->width()/2 - winPixmap.width()/2, -winPixmap.height());

    //创建金币背景图
    for(int i = 0; i < 4; i++)
    {
        for(int j = 0; j < 4; j++)
        {
            QLabel *coinLabel = new QLabel;
            coinLabel->setGeometry(0,0,50,50);
            coinLabel->setPixmap(QPixmap(":/res/BoardNode(1).png"));
            coinLabel->setParent(this);
            coinLabel->move(57+i*50, 200+j*50);

            QString str ;
            if(gameArr[i][j] == 1)
                str = QString(":/res/Coin0001.png");
            else
                str = QString(":/res/Coin0008.png");
            MyCoin *coin = new MyCoin(str);
            coin->setParent(this);
            coin->move(58 + i*50,203+j*50);
            coin->xPos = i;
            coin->yPos = j;
            coin->flag = this->gameArr[i][j];
            //将金币放入到金币的二维数组中
            myCoinBtn[i][j] = coin;
            //点击金币翻转
            connect(coin,&MyCoin::clicked,[=](){
                //播放翻金币音效
                coinSound->play();
                //当我点击的时候，禁用其他按钮，直到周围按钮翻转完毕，还原
                for(int i = 0; i < 4; i++)
                {
                    for(int j = 0; j < 4; j++)
                    {
                        myCoinBtn[i][j]->isWin = true;
                    }
                }
                coin->changeFlag();
                gameArr[i][j] = gameArr[i][j]?0:1;
                //延时翻转周围硬币
                QTimer::singleShot(300, this,[=](){
                    if(coin->xPos+1 <=3)
                    {
                        myCoinBtn[coin->xPos+1][coin->yPos]->changeFlag();
                        this->gameArr[coin->xPos+1][coin->yPos] = this->gameArr[coin->xPos+1][coin->yPos]== 0 ? 1 : 0;
                    }
                    if(coin->xPos-1>=0)
                    {
                        myCoinBtn[coin->xPos-1][coin->yPos]->changeFlag();
                        this->gameArr[coin->xPos-1][coin->yPos] = this->gameArr[coin->xPos-1][coin->yPos]== 0 ? 1 : 0;
                    }
                    if(coin->yPos+1<=3)
                    {
                        myCoinBtn[coin->xPos][coin->yPos+1]->changeFlag();
                        this->gameArr[coin->xPos][coin->yPos+1] = this->gameArr[coin->xPos+1][coin->yPos]== 0 ? 1 : 0;
                    }
                    if(coin->yPos-1>=0)
                    {
                        myCoinBtn[coin->xPos][coin->yPos-1]->changeFlag();
                        this->gameArr[coin->xPos][coin->yPos-1] = this->gameArr[coin->xPos+1][coin->yPos]== 0 ? 1 : 0;
                    }

                    //还原按钮状态
                    for(int i = 0; i < 4; i++)
                    {
                        for(int j = 0; j < 4; j++)
                        {
                            myCoinBtn[i][j]->isWin = false;
                        }
                    }

                    this->isWin = true;
                    for (int  i= 0;  i< 4; i++) {
                        for (int j = 0; j < 4; j++) {
                            if(myCoinBtn[i][j]->flag == false)
                            {
                                this->isWin = false;
                                break;
                            }
                        }
                    }
                    if(this->isWin == true)
                    {
                        //将所有按钮的胜利标志全部改为true
                        for (int  i= 0;  i< 4; i++) {
                            for (int j = 0; j < 4; j++) {
                                myCoinBtn[i][j]->isWin = true;
                            }
                        }
                        //播放胜利音效
                        winSound->play();
                        //将胜利图片移动下来
                        QPropertyAnimation *winAnimation = new QPropertyAnimation(winLabel,"geometry");
                        //设置时间间隔
                        winAnimation->setDuration(1000);
                        //设置开始位置
                        winAnimation->setStartValue(QRect(winLabel->x(),winLabel->y(),winLabel->width(),winLabel->height()));
                        //设置结束位置
                        winAnimation->setEndValue(QRect(winLabel->x(),winLabel->y()+114,winLabel->width(),winLabel->height()));
                        //设置缓和曲线
                        winAnimation->setEasingCurve(QEasingCurve::OutBounce);
                        //执行动画
                        winAnimation->start();
                    }
                });
            });
        }
    }
}

void PlayScene::paintEvent(QPaintEvent *)
{
    //创建画家对象
    QPainter painter(this);
    painter.drawPixmap(0,0,this->width(),this->height(),QPixmap(":/res/OtherSceneBg.png"));

    QPixmap pix;
    pix.load(":/res/Title.png");
    pix = pix.scaled(pix.width()*0.5,pix.height()*0.5);
    painter.drawPixmap(10,30,pix.width(),pix.height(),pix);
}



