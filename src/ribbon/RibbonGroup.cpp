#include "RibbonGroup.h"
#include "RibbonButton.h"
#include <QPainter>
#include <QHBoxLayout>

RibbonGroup::RibbonGroup(const QString &title, QWidget *parent)
    : QWidget(parent), m_title(title) {}

QString RibbonGroup::title() const { return m_title; }
void RibbonGroup::setTitle(const QString &title) { m_title = title; update(); }

RibbonButton *RibbonGroup::addLargeButton(const QIcon &icon, const QString &text,
                                          const QString &tooltip)
{
    auto *btn = new RibbonButton(icon, text, RibbonButton::ButtonStyle::LargeIcon, this);
    if (!tooltip.isEmpty()) btn->setToolTip(tooltip);
    m_widgets.append(btn);
    relayout();
    return btn;
}

RibbonButton *RibbonGroup::addSmallButton(const QIcon &icon, const QString &text,
                                          const QString &tooltip)
{
    auto *btn = new RibbonButton(icon, text, RibbonButton::ButtonStyle::SmallIcon, this);
    if (!tooltip.isEmpty()) btn->setToolTip(tooltip);
    m_widgets.append(btn);
    relayout();
    return btn;
}

void RibbonGroup::addWidget(QWidget *widget)
{
    widget->setParent(this);
    m_widgets.append(widget);
    relayout();
}

void RibbonGroup::addSeparator()
{
    auto *sep = new QWidget(this);
    sep->setFixedWidth(6);
    sep->setObjectName("RibbonSeparator");
    m_widgets.append(sep);
    relayout();
}

void RibbonGroup::setColumnCount(int cols) { m_columnCount = cols; relayout(); }
int  RibbonGroup::columnCount() const { return m_columnCount; }
bool RibbonGroup::isCollapsed() const { return m_collapsed; }

void RibbonGroup::setCollapsed(bool collapsed)
{
    m_collapsed = collapsed;
    for (auto *w : m_widgets) w->setVisible(!collapsed);
    updateGeometry();
    update();
}

void RibbonGroup::relayout()
{
    // 简单水平排列：大按钮直接并排，小按钮每列最多 m_columnCount 行
    int x = Padding;
    int contentH = sizeHint().height() - TitleBarHeight - Padding * 2;

    // 分两组：大按钮和小按钮列
    QList<QWidget *> largeWidgets, smallWidgets;
    for (auto *w : m_widgets) {
        auto *btn = qobject_cast<RibbonButton *>(w);
        if (btn && btn->buttonStyle() == RibbonButton::ButtonStyle::LargeIcon)
            largeWidgets.append(w);
        else
            smallWidgets.append(w);
    }

    for (auto *w : largeWidgets) {
        w->move(x, Padding);
        w->resize(w->sizeHint());
        x += w->sizeHint().width() + Padding;
    }

    int smallH = (contentH - Padding * (m_columnCount - 1)) / m_columnCount;
    // 预计算统一列宽（取所有小按钮中最大宽度）
    int colW = 0;
    for (auto *w : smallWidgets)
        if (w->objectName() != "RibbonSeparator")
            colW = qMax(colW, w->sizeHint().width());

    int row = 0;
    int colX = x;
    for (auto *w : smallWidgets) {
        if (w->objectName() == "RibbonSeparator") {
            colX += 6;
            row = 0;
            continue;
        }
        int y = Padding + row * (smallH + Padding);
        w->move(colX, y);
        w->resize(colW, smallH);
        row++;
        if (row >= m_columnCount) { row = 0; colX += colW + Padding; }
    }

    updateGeometry();
    update();
}

void RibbonGroup::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    QRect r = rect();

    // 右侧分隔线
    p.setPen(QColor(0xC8, 0xC8, 0xC8));
    p.drawLine(r.right(), r.top() + 4, r.right(), r.bottom() - TitleBarHeight - 4);

    // 底部标题栏
    QRect titleRect(0, r.height() - TitleBarHeight, r.width(), TitleBarHeight);
    p.setPen(QColor(0x60, 0x60, 0x60));
    p.setFont(QFont("Segoe UI", 7));
    p.drawText(titleRect, Qt::AlignCenter, m_title);
}

QSize RibbonGroup::sizeHint() const
{
    if (m_collapsed) return QSize(40, 92);

    int w = Padding;
    for (auto *widget : m_widgets) {
        auto *btn = qobject_cast<RibbonButton *>(widget);
        if (btn && btn->buttonStyle() == RibbonButton::ButtonStyle::LargeIcon)
            w += btn->sizeHint().width() + Padding;
        else if (widget->objectName() == "RibbonSeparator")
            w += 6;
    }
    // 小按钮列宽估算
    int smallColW = 0;
    for (auto *widget : m_widgets) {
        auto *btn = qobject_cast<RibbonButton *>(widget);
        if (btn && btn->buttonStyle() != RibbonButton::ButtonStyle::LargeIcon)
            smallColW = qMax(smallColW, btn->sizeHint().width());
    }
    if (smallColW > 0) w += smallColW + Padding;

    return QSize(qMax(w, m_columnCount > 0 ? 60 : 40), 92);
}

QSize RibbonGroup::minimumSizeHint() const { return sizeHint(); }
