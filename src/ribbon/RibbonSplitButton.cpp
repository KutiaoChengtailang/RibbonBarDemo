#include "RibbonSplitButton.h"
#include <QPainter>
#include <QMouseEvent>

RibbonSplitButton::RibbonSplitButton(const QIcon &icon, const QString &text, QWidget *parent)
    : RibbonButton(icon, text, ButtonStyle::LargeIcon, parent) {}

QMenu *RibbonSplitButton::menu() const { return m_menu; }

void RibbonSplitButton::setMenu(QMenu *menu) { m_menu = menu; }

void RibbonSplitButton::addMenuAction(QAction *action)
{
    if (!m_menu) m_menu = new QMenu(this);
    m_menu->addAction(action);
}

QRect RibbonSplitButton::mainRect() const
{
    return QRect(0, 0, width(), height() - 14);
}

QRect RibbonSplitButton::arrowRect() const
{
    return QRect(0, height() - 14, width(), 14);
}

void RibbonSplitButton::mousePressEvent(QMouseEvent *e)
{
    if (arrowRect().contains(e->pos())) {
        m_arrowPressed = true;
        update();
    } else {
        RibbonButton::mousePressEvent(e);
    }
}

void RibbonSplitButton::mouseReleaseEvent(QMouseEvent *e)
{
    if (m_arrowPressed) {
        m_arrowPressed = false;
        update();
        if (m_menu) {
            emit menuAboutToShow();
            m_menu->exec(mapToGlobal(QPoint(0, height())));
        }
    } else {
        RibbonButton::mouseReleaseEvent(e);
        if (mainRect().contains(e->pos()))
            emit mainClicked();
    }
}

void RibbonSplitButton::paintEvent(QPaintEvent *e)
{
    RibbonButton::paintEvent(e);
    QPainter p(this);
    // 分隔线
    QRect ar = arrowRect();
    p.setPen(QColor(0xC0, 0xC0, 0xC0));
    p.drawLine(ar.left(), ar.top(), ar.right(), ar.top());
    // 下拉箭头
    int cx = ar.center().x();
    int cy = ar.center().y();
    QPolygon arrow;
    arrow << QPoint(cx - 4, cy - 2) << QPoint(cx + 4, cy - 2) << QPoint(cx, cy + 3);
    p.setBrush(isEnabled() ? Qt::black : QColor(0xA0, 0xA0, 0xA0));
    p.setPen(Qt::NoPen);
    p.drawPolygon(arrow);
}

QSize RibbonSplitButton::sizeHint() const
{
    return QSize(56, 86);
}
