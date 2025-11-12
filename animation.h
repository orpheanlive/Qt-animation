#ifndef ANIMATION_H
#define ANIMATION_H

#include <QWidget>
#include <QPropertyAnimation>
#include <QPainter>
#include <QEnterEvent>

class Animation : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(qreal scaleFactor READ scaleFactor WRITE setScaleFactor NOTIFY scaleFactorChanged)

public:
    explicit Animation(QWidget *parent = nullptr);
    ~Animation() override = default;

    void setText(const QString &text);//设置显示文本
    void setPicture(const QString &picturePath);//设置图片路径
    qreal scaleFactor() const { return m_scaleFactor; }//获取当前缩放因子
    void setScaleFactor(qreal factor);//设置缩放因子

signals:
    void scaleFactorChanged();//缩放因子变化信号

protected://重写Qt事件处理函数
    void enterEvent(QEnterEvent *event) override;//鼠标进入事件
    void leaveEvent(QEvent *event) override;//鼠标离开事件
    void paintEvent(QPaintEvent *event) override;//绘制事件

private slots:
    void updateAnimationState();//更新动画状态

private:
    // 私有辅助方法
    void setupAnimations();   // 初始化动画系统
    void updatePixmapSize();  // 更新图片尺寸

    // 成员变量
    bool m_isHovered = false;     // 鼠标悬停状态标志
    qreal m_scaleFactor = 1.0;    // 当前缩放因子
    qreal m_normalScale = 1.0;    // 正常状态缩放值
    qreal m_hoverScale = 3.0;     // 悬停状态缩放值

    QString m_text;          // 显示的文本内容
    QString m_picturePath;   // 图片文件路径
    QPixmap m_pixmap;        // 图片对象
    QSize m_originalSize;    // 图片原始尺寸

    // 动画对象智能指针
    std::unique_ptr<QPropertyAnimation> m_enterAnimation;  // 进入动画
    std::unique_ptr<QPropertyAnimation> m_leaveAnimation;  // 离开动画
};

#endif // ANIMATION_H
