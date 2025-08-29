#include "mainscene.h"
#include "ui_mainscene.h"
#include "QPainter"
#include "QDebug"
#include "mypushbutton.h"
#include "QTimer"
#include "QSoundEffect"

MainScene::MainScene(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainScene)
{
    ui->setupUi(this);
    //设置固定大小
    setFixedSize(320,588);
    //设置图标
    setWindowIcon(QIcon(":/res/Coin0001.png"));
    //设置标题
    setWindowTitle("翻金币");
    //退出按钮的实现
    connect(ui->actionexit,&QAction::triggered,[=](){
        this->close();
    });

    //创建开始按钮音效
    QSoundEffect *startSound = new QSoundEffect(this);
    //添加音效资源
    startSound->setSource(QUrl::fromLocalFile(":/res/TapButtonSound.wav"));
    //设置音量（0.0 到 1.0）
    startSound->setVolume(1.0f);

    //创建开始按钮
    MyPushButton *startbtn = new MyPushButton(":/res/MenuSceneStartButton.png");
    startbtn->setParent(this);
    startbtn->move(this->width()/2 - startbtn->width()/2, this->height() * 0.7);
    //创建选择关卡场景
    ChooseLevelScene *chooseScene = new ChooseLevelScene;
    //监听选择关卡中返回按钮是否发出信号
    connect(chooseScene,&ChooseLevelScene::chooseSenceBack,this,[=](){
        this->setGeometry(chooseScene->geometry());
        //隐藏选择关卡按钮
        chooseScene->hide();
        //显示主场景
        this->show();
    });
    //设置弹跳动画
    connect(startbtn,&MyPushButton::clicked,[=](){
        // 播放音效
        startSound->play();
        startbtn->zoom(MyPushButton::DOWN);
        startbtn->zoom(MyPushButton::UP);
        //延时进入下一个场景
        QTimer::singleShot(500,this,[=](){
            //设置chooseScene场景的位置
            chooseScene->setGeometry(this->geometry());
            //隐藏当前场景
            this->hide();
            //显示选择关卡场景
            chooseScene->show();
        });
    });
}

void MainScene::paintEvent(QPaintEvent *)
{
    //创建一个画家
    QPainter painter(this);
    painter.drawPixmap(0,0,this->width(),this->height(),QPixmap(":/res/PlayLevelSceneBg.png"));

    QPixmap pix(":/res/Title.png");
    //缩放图标
    pix = pix.scaled(pix.width()*0.5, pix.height()*0.5);
    //画背景上的图标
    painter.drawPixmap(10,30,pix);

}

MainScene::~MainScene()
{
    delete ui;
}
