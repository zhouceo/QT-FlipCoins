#include "chooselevelscene.h"
#include "QMenuBar"
#include "QPainter"
#include "QTimer"
#include "mypushbutton.h"
#include "QLabel"
#include "QDebug"
#include "playscene.h"
#include "QSoundEffect"

ChooseLevelScene::ChooseLevelScene(QWidget *parent)
    : QMainWindow{parent}
{
    //设置固定大小
    this->setFixedSize(320,588);
    //设置图标
    this->setWindowIcon(QIcon(":/res/Coin0001.png"));
    //设置标题
    this->setWindowTitle("选择关卡");
    //创建菜单栏
    QMenuBar *bar = menuBar();
    setMenuBar(bar);
    //创建菜单
    QMenu *optionBar = bar->addMenu("操作");
    //创建菜单项
    QAction *exitBar = optionBar->addAction("退出");
    //点击退出游戏
    connect(exitBar,&QAction::triggered,[=](){
        this->close();
    });

    //选择关卡音效
    QSoundEffect *selectSound = new QSoundEffect(this);
    //添加音效资源
    selectSound->setSource(QUrl::fromLocalFile(":/res/TapButtonSound.wav"));
    //设置音量（0.0 到 1.0）
    selectSound->setVolume(1.0f);

    //返回按钮音效
    QSoundEffect *backSound = new QSoundEffect(this);
    //添加音效资源
    backSound->setSource(QUrl::fromLocalFile(":/res/BackButtonSound.wav"));
    //设置音量（0.0 到 1.0）
    backSound->setVolume(1.0f);

    //创建返回按钮
    MyPushButton *backBtn = new MyPushButton(":/res/BackButton.png",":/res/BackButtonSelected.png");
    backBtn->setParent(this);
    backBtn->move(this->width()-backBtn->width(),this->height()-backBtn->height());

    //点击按钮，触发信号
    connect(backBtn,&MyPushButton::clicked,[=](){
        //播放返回按钮音效
        backSound->play();

        QTimer::singleShot(300,this,[=](){
            emit this->chooseSenceBack();
        });
    });


    for(int i = 0; i < 20; i++)
    {
        //创建选择关卡按钮
        MyPushButton *selectBtn = new MyPushButton(":/res/LevelIcon.png");
        selectBtn->setParent(this);
        selectBtn->move(25+(i%4)*70, 140+(i/4)*70);
        connect(selectBtn,&MyPushButton::clicked,[=](){
            //播放选择关卡音效
            selectSound->play();

            this->hide();//隐藏当前界面
            PlayScene *playScene = new PlayScene(i+1);

            //设置游戏场景位置
            playScene->setGeometry(this->geometry());

            playScene->show();//显示关卡界面

            //选择关卡场景监听关卡信号
            connect(playScene,&PlayScene::playSenceBack,this,[=](){
                this->setGeometry(playScene->geometry());
                this->show();
                delete playScene;
            });
        });
        //使用标签将数字放入按钮内
        QLabel *label = new QLabel;
        label->setParent(this);
        //设置标签大小和按钮大小一致
        label->setFixedSize(selectBtn->width(),selectBtn->height());
        //设置文字
        label->setText(QString::number(i+1));
        //设置文字风格
        label->setStyleSheet("color:black;");
        //移动标签位置
        label->move(25+(i%4)*70, 140+(i/4)*70);
        //设置label上文字的对齐方式(居中)
        label->setAlignment(Qt::AlignCenter);
        //设置让鼠标进行穿透
        label->setAttribute(Qt::WA_TransparentForMouseEvents);
    }
}


void ChooseLevelScene::paintEvent(QPaintEvent *)
{
    //创建画家对象
    QPainter painter(this);
    //画图
    painter.drawPixmap(0,0,this->width(),this->height(),QPixmap(":/res/OtherSceneBg.png"));

    QPixmap pix;
    pix.load(":/res/Title.png");

    painter.drawPixmap((this->width()/2 - pix.width()/2),30,pix.width(),pix.height(),pix);
}
