#include "widget.h"
#include "animation.h"
#include <QHBoxLayout>
#include <QVBoxLayout>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    // 设置窗口
    setStyleSheet("QWidget { background-color: #2b2b2b; color: #87ceeb; }");
    setWindowTitle("锦瑟的小程序");
    resize(800, 600);

    // 创建主布局
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(50, 50, 50, 50);

    // 手动创建 Animation 控件
    Animation *globeWidget = new Animation(this);
    globeWidget->setText("Globe");
    globeWidget->setPicture(":/icon/globe.svg");

    Animation *homeWidget = new Animation(this);
    homeWidget->setText("Home");
    homeWidget->setPicture(":/icon/home.svg");

    Animation *databaseWidget = new Animation(this);
    databaseWidget->setText("Database");
    databaseWidget->setPicture(":/icon/database.svg");

    Animation *downloadWidget = new Animation(this);
    downloadWidget->setText("Sun");
    downloadWidget->setPicture(":/icon/sun.svg");

    // 添加到布局
    mainLayout->addWidget(globeWidget);
    mainLayout->addWidget(homeWidget);
    mainLayout->addWidget(databaseWidget);
    mainLayout->addWidget(downloadWidget);

    setLayout(mainLayout);
}
