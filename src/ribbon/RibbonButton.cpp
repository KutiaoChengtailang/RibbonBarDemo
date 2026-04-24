#include "RibbonButton.h"
#include <QPainter>
#include <QStyleOption>

RibbonButton::RibbonButton(QWidget *parent)
    : QAbstractButton(parent) {}

RibbonButton::RibbonButton(const QIcon &icon, const QString &text,
                           ButtonStyle style, QWidget *parent)
    : QAbstractButton(parent), m_style(style)
{
    setIcon(icon);
    setText(text);
}

RibbonButton::ButtonStyle RibbonButton::buttonStyle() const { return m_style; }

void RibbonButton::setButtonStyle(ButtonStyle style)
{
    if (m_style == style) return;
    m_style = style;
    updateGeometry();
    update();
}

void RibbonButton::setShortcutKey(const QString &keyHint) { m_shortcutKey = keyHint; }
QString RibbonButton::shortcutKey() const { return m_shortcutKey; }

void RibbonButton::enterEvent(QEvent *e)
{
    m_hovered = true;
    update();
    emit hovered();
    QAbstractButton::enterEvent(e);
}

void RibbonButton::leaveEvent(QEvent *e)
{
    m_hovered = false;
    update();
    QAbstractButton::leaveEvent(e);
}

void RibbonButton::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    QRect r = rect();

    // 背景
    if (isDown()) {
        p.fillRect(r, QColor(0x9B, 0xC9, 0xF5));
        p.setPen(QColor(0x70, 0xB0, 0xE0));
        p.drawRect(r.adjusted(0, 0, -1, -1));
    } else if (m_hovered) {
        p.fillRect(r, QColor(0xC7, 0xDE, 0xF8));
        p.setPen(QColor(0x70, 0xB0, 0xE0));
        p.drawRect(r.adjusted(0, 0, -1, -1));
    } else if (isChecked()) {
        p.fillRect(r, QColor(0xB5, 0xD5, 0xF5));
    }

    QColor textColor = isEnabled() ? Qt::black : QColor(0xA0, 0xA0, 0xA0);
    p.setPen(textColor);

    if (m_style == ButtonStyle::LargeIcon) {
        // 图标居中上方，文字居中下方
        int iconSize = 32;
        int iconX = (r.width() - iconSize) / 2;
        int iconY = 6;
        if (!icon().isNull())
            icon().paint(&p, iconX, iconY, iconSize, iconSize,
                         Qt::AlignCenter, isEnabled() ? QIcon::Normal : QIcon::Disabled);
        QRect textRect(0, iconY + iconSize + 2, r.width(), r.height() - iconY - iconSize - 2);
        p.setFont(QFont("Segoe UI", 8));
        p.drawText(textRect, Qt::AlignHCenter | Qt::AlignTop | Qt::TextWordWrap, text());
    } else if (m_style == ButtonStyle::SmallIcon) {
        // 图标左侧，文字右侧
        int iconSize = 16;
        int iconY = (r.height() - iconSize) / 2;
        if (!icon().isNull())
            icon().paint(&p, 4, iconY, iconSize, iconSize,
                         Qt::AlignCenter, isEnabled() ? QIcon::Normal : QIcon::Disabled);
        QRect textRect(4 + iconSize + 4, 0, r.width() - iconSize - 12, r.height());
        p.setFont(QFont("Segoe UI", 8));
        p.drawText(textRect, Qt::AlignVCenter | Qt::AlignLeft, text());
    } else {
        // IconOnly
        int iconSize = 16;
        int iconX = (r.width() - iconSize) / 2;
        int iconY = (r.height() - iconSize) / 2;
        if (!icon().isNull())
            icon().paint(&p, iconX, iconY, iconSize, iconSize,
                         Qt::AlignCenter, isEnabled() ? QIcon::Normal : QIcon::Disabled);
    }
}

QSize RibbonButton::sizeHint() const
{
    if (m_style == ButtonStyle::LargeIcon)
        return QSize(56, 72);
    return QSize(qMax(80, fontMetrics().horizontalAdvance(text()) + 28), 22);
}

QSize RibbonButton::minimumSizeHint() const { return sizeHint(); }
