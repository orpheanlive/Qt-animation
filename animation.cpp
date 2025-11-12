#include "animation.h"
#include <QPainter>

// 构造函数：初始化父组件并设置动画系统
Animation::Animation(QWidget *parent)
    : QWidget(parent)
{
    setupAnimations();  // 调用动画初始化函数
}

// 设置动画系统：创建并配置进入和离开动画
void Animation::setupAnimations()
{
    // 创建进入动画，绑定到scaleFactor属性
    m_enterAnimation = std::make_unique<QPropertyAnimation>(this, "scaleFactor");
    m_enterAnimation->setDuration(300);                    // 设置动画时长300ms
    m_enterAnimation->setEasingCurve(QEasingCurve::OutCubic);  // 设置缓动曲线为OutCubic

    // 创建离开动画，同样绑定到scaleFactor属性
    m_leaveAnimation = std::make_unique<QPropertyAnimation>(this, "scaleFactor");
    m_leaveAnimation->setDuration(300);
    m_leaveAnimation->setEasingCurve(QEasingCurve::OutCubic);

    // 连接缩放因子变化信号到更新槽函数
    connect(this, &Animation::scaleFactorChanged, this, &Animation::updateAnimationState);
}

// 设置显示文本并触发重绘
void Animation::setText(const QString &text)
{
    m_text = text;
    update();  // 请求重绘以显示新文本
}

// 设置图片：加载图片文件并更新显示
void Animation::setPicture(const QString &picturePath)
{
    m_picturePath = picturePath;
    m_pixmap.load(picturePath);  // 从文件路径加载图片

    // 如果图片加载成功，保存原始尺寸并更新图片大小
    if (!m_pixmap.isNull()) {
        m_originalSize = m_pixmap.size();
        updatePixmapSize();
    }
    update();  // 请求重绘以显示新图片
}

// 设置缩放因子：如果值发生变化则更新并发出信号
void Animation::setScaleFactor(qreal factor)
{
    // 使用模糊比较避免浮点数精度问题
    if (qFuzzyCompare(m_scaleFactor, factor))
        return;

    m_scaleFactor = factor;
    updatePixmapSize();        // 更新图片尺寸
    emit scaleFactorChanged(); // 发出缩放因子变化信号
}

// 鼠标进入事件处理：启动进入动画
void Animation::enterEvent(QEnterEvent *event)
{
    Q_UNUSED(event)  // 标记未使用参数
    m_isHovered = true;  // 设置悬停状态

    // 配置并启动进入动画：从当前值缩放到悬停值
    m_enterAnimation->setStartValue(m_scaleFactor);
    m_enterAnimation->setEndValue(m_hoverScale);
    m_enterAnimation->start();
}

// 鼠标离开事件处理：启动离开动画
void Animation::leaveEvent(QEvent *event)
{
    Q_UNUSED(event)
    m_isHovered = false;  // 清除悬停状态

    // 配置并启动离开动画：从当前值缩放到正常值
    m_leaveAnimation->setStartValue(m_scaleFactor);
    m_leaveAnimation->setEndValue(m_normalScale);
    m_leaveAnimation->start();
}

// 绘制事件：渲染图片和文本
void Animation::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    // 如果图片为空则直接返回
    if (m_pixmap.isNull())
        return;

    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);  // 设置平滑变换渲染提示

    // 计算缩放后的尺寸和居中位置
    const QSize scaledSize = m_originalSize * m_scaleFactor;
    const QPoint centerPoint((width() - scaledSize.width()) / 2, (height() - scaledSize.height()) / 2);

    // 绘制缩放后的图片到居中矩形区域
    painter.drawPixmap(QRect(centerPoint, scaledSize), m_pixmap);

    // 如果有文本，在底部居中绘制
    if (!m_text.isEmpty()) {
        painter.drawText(QRect(0, height() - 20, width(), 20), Qt::AlignCenter, m_text);
    }
}

// 更新动画状态：触发重绘以反映动画变化
void Animation::updateAnimationState()
{
    update();  // 请求重绘
}

// 更新图片尺寸：实际尺寸更新在paintEvent中处理
void Animation::updatePixmapSize()
{
    // 尺寸更新通过paintEvent自动处理
}
