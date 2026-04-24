#include "RibbonTabBar.h"
#include <QPainter>
#include <QMouseEvent>
#include <QFontMetrics>

RibbonTabBar::RibbonTabBar(QWidget *parent) : QWidget(parent)
{
    setFixedHeight(TabHeight);
}

int RibbonTabBar::addTab(const QString &name)
{
    RibbonTabInfo info;
    info.name = name;
    m_tabs.append(info);
    update();
    return m_tabs.size() - 1;
}

int RibbonTabBar::addContextualTab(const QString &name, const QColor &color)
{
    RibbonTabInfo info;
    info.name            = name;
    info.contextual      = true;
    info.contextualColor = color;
    info.visible         = false; // 默认隐藏，由外部控制显示
    m_tabs.append(info);
    update();
    return m_tabs.size() - 1;
}

void RibbonTabBar::removeTab(int index)
{
    if (index < 0 || index >= m_tabs.size()) return;
    m_tabs.removeAt(index);
    if (m_currentIndex >= m_tabs.size())
        m_currentIndex = qMax(0, m_tabs.size() - 1);
    update();
}

void RibbonTabBar::setTabVisible(int index, bool visible)
{
    if (index < 0 || index >= m_tabs.size()) return;
    m_tabs[index].visible = visible;
    update();
}

int RibbonTabBar::currentIndex() const { return m_currentIndex; }

void RibbonTabBar::setCurrentIndex(int index)
{
    if (index == m_currentIndex || index < 0 || index >= m_tabs.size()) return;
    m_currentIndex = index;
    update();
    emit currentChanged(index);
}

QString RibbonTabBar::tabName(int index) const
{
    if (index < 0 || index >= m_tabs.size()) return {};
    return m_tabs[index].name;
}

int RibbonTabBar::tabCount() const { return m_tabs.size(); }

QRect RibbonTabBar::tabRect(int index) const
{
    QFont f("Segoe UI", 9);
    QFontMetrics fm(f);
    int x = 0;
    for (int i = 0; i < m_tabs.size(); ++i) {
        if (!m_tabs[i].visible) continue;
        int w = fm.horizontalAdvance(m_tabs[i].name) + TabPadding * 2;
        if (i == index) return QRect(x, 0, w, TabHeight);
        x += w;
    }
    return {};
}

int RibbonTabBar::tabAtPos(const QPoint &pos) const
{
    QFont f("Segoe UI", 9);
    QFontMetrics fm(f);
    int x = 0;
    for (int i = 0; i < m_tabs.size(); ++i) {
        if (!m_tabs[i].visible) continue;
        int w = fm.horizontalAdvance(m_tabs[i].name) + TabPadding * 2;
        if (QRect(x, 0, w, TabHeight).contains(pos)) return i;
        x += w;
    }
    return -1;
}

void RibbonTabBar::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    // 背景
    p.fillRect(rect(), QColor(0x2B, 0x57, 0x9A));

    QFont f("Segoe UI", 9);
    QFontMetrics fm(f);
    p.setFont(f);

    int x = 0;
    for (int i = 0; i < m_tabs.size(); ++i) {
        if (!m_tabs[i].visible) continue;
        int w = fm.horizontalAdvance(m_tabs[i].name) + TabPadding * 2;
        QRect r(x, 0, w, TabHeight);

        if (i == m_currentIndex) {
            // 激活 Tab：白色背景
            p.fillRect(r, QColor(0xF0, 0xF0, 0xF0));
            p.setPen(QColor(0x2B, 0x57, 0x9A));
        } else if (m_tabs[i].contextual) {
            // 上下文 Tab：彩色标识
            p.fillRect(QRect(r.x(), r.bottom() - 3, r.width(), 3), m_tabs[i].contextualColor);
            p.setPen(Qt::white);
        } else {
            p.setPen(Qt::white);
        }

        p.drawText(r, Qt::AlignCenter, m_tabs[i].name);
        x += w;
    }
}

void RibbonTabBar::mousePressEvent(QMouseEvent *e)
{
    int idx = tabAtPos(e->pos());
    if (idx >= 0) setCurrentIndex(idx);
}

void RibbonTabBar::mouseDoubleClickEvent(QMouseEvent *e)
{
    int idx = tabAtPos(e->pos());
    if (idx >= 0) emit tabDoubleClicked(idx);
}

QSize RibbonTabBar::sizeHint() const { return QSize(400, TabHeight); }
