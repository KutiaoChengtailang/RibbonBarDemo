#include "RibbonApplicationButton.h"
#include <QPainter>
#include <QMouseEvent>

RibbonApplicationButton::RibbonApplicationButton(QWidget *parent)
    : QAbstractButton(parent)
{
    setText("文件");
    setCursor(Qt::PointingHandCursor);
}

QMenu *RibbonApplicationButton::menu() const { return m_menu; }
void   RibbonApplicationButton::setMenu(QMenu *menu) { m_menu = menu; }

void RibbonApplicationButton::addQuickAccessAction(QAction *action)
{
    m_quickActions.append(action);
}

void RibbonApplicationButton::removeQuickAccessAction(QAction *action)
{
    m_quickActions.removeOne(action);
}

QList<QAction *> RibbonApplicationButton::quickAccessActions() const
{
    return m_quickActions;
}

void RibbonApplicationButton::mousePressEvent(QMouseEvent *e)
{
    QAbstractButton::mousePressEvent(e);
    if (m_menu) {
        emit menuRequested();
        m_menu->exec(mapToGlobal(QPoint(0, height())));
    }
}

void RibbonApplicationButton::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QColor bg = isDown() ? QColor(0x1A, 0x40, 0x7A)
                         : (underMouse() ? QColor(0x3A, 0x6E, 0xBF)
                                         : QColor(0x2B, 0x57, 0x9A));
    p.fillRect(rect(), bg);
    p.setPen(Qt::white);
    p.setFont(QFont("Segoe UI", 9, QFont::Bold));
    p.drawText(rect(), Qt::AlignCenter, text());
}

QSize RibbonApplicationButton::sizeHint() const { return QSize(60, 28); }
