#include "RibbonSplitButton.h"
#include "RibbonTheme.h"
#include <QMouseEvent>
#include <QPainter>

namespace {
constexpr int kSplitArrowHeight = 14;
}

RibbonSplitButton::RibbonSplitButton(const QIcon &Icon, const QString &Text, QWidget *parent)
    : RibbonButton(Icon, Text, ButtonStyle::LargeIcon, parent) {}

QMenu *RibbonSplitButton::menu() const { return MMenu; }

void RibbonSplitButton::setMenu(QMenu *Menu) { MMenu = Menu; }

void RibbonSplitButton::addMenuAction(QAction *Action)
{
    if (!Action)
        return;

    if (!MMenu)
        MMenu = new QMenu(this);

    MMenu->addAction(Action);
}

QRect RibbonSplitButton::mainRect() const
{
    return QRect(0, 0, width(), qMax(0, height() - kSplitArrowHeight));
}

QRect RibbonSplitButton::arrowRect() const
{
    return QRect(0, qMax(0, height() - kSplitArrowHeight), width(),
                 qMin(kSplitArrowHeight, height()));
}

void RibbonSplitButton::mousePressEvent(QMouseEvent *E)
{
    if (E->button() == Qt::LeftButton && arrowRect().contains(E->pos())) {
        MArrowPressed = true;
        update();
        return;
    }

    RibbonButton::mousePressEvent(E);
}

void RibbonSplitButton::mouseReleaseEvent(QMouseEvent *E)
{
    if (MArrowPressed) {
        const bool ShouldShowMenu =
            MMenu && E->button() == Qt::LeftButton && arrowRect().contains(E->pos());
        MArrowPressed = false;
        update();

        if (ShouldShowMenu) {
            emit menuAboutToShow();
            MMenu->popup(mapToGlobal(QPoint(0, height())));
        }
        return;
    }

    RibbonButton::mouseReleaseEvent(E);
    if (E->button() == Qt::LeftButton && mainRect().contains(E->pos()))
        emit mainClicked();
}

void RibbonSplitButton::paintEvent(QPaintEvent *E)
{
    Q_UNUSED(E);

    const auto &Theme = RibbonTheme::resolve(this);

    QPainter P(this);
    P.setRenderHint(QPainter::Antialiasing, false);

    const QRect R  = rect();
    const QRect Mr = mainRect();
    const QRect Ar = arrowRect();

    QColor Background = Qt::transparent;
    QColor Border     = Theme.ButtonBorder;
    QColor TextColor  = isEnabled() ? Theme.ButtonText : Theme.ButtonDisabledText;

    if (MArrowPressed || isDown()) {
        Background = Theme.ButtonPressBackground;
        Border     = Theme.ButtonHoverBorder;
    } else if (isChecked()) {
        Background = Theme.ButtonCheckedBackground;
        Border     = Theme.ButtonHoverBorder;
    } else if (underMouse()) {
        Background = Theme.ButtonHoverBackground;
        Border     = Theme.ButtonHoverBorder;
    }

    if (Background.alpha() > 0 || Background != Qt::transparent)
        P.fillRect(R.adjusted(0, 0, -1, -1), Background);

    if (Border.alpha() > 0 && (Background != Qt::transparent || hasFocus())) {
        P.setPen(Border);
        P.drawRect(R.adjusted(0, 0, -1, -1));
    }

    P.setPen(TextColor);
    P.setFont(Theme.ButtonFont);

    const int IconSize = Theme.LargeIconSize;
    const int IconX    = Mr.x() + (Mr.width() - IconSize) / 2;
    const int IconY    = Mr.y() + Theme.Padding + 2;

    if (!icon().isNull() && Mr.height() > 0) {
        icon().paint(&P, IconX, IconY, IconSize, IconSize,
                     Qt::AlignCenter, isEnabled() ? QIcon::Normal : QIcon::Disabled);
    }

    QRect TextRect(Mr.x() + Theme.Padding,
                   IconY + IconSize + Theme.Padding,
                   Mr.width() - Theme.Padding * 2,
                   qMax(0, Mr.bottom() - (IconY + IconSize + Theme.Padding) - Theme.Padding + 1));
    P.drawText(TextRect, Qt::AlignHCenter | Qt::AlignTop | Qt::TextWordWrap, text());

    if (Ar.height() > 0) {
        P.setPen(Theme.GroupBorder);
        P.drawLine(Ar.left(), Ar.top(), Ar.right(), Ar.top());
    }

    const int Cx = Ar.center().x();
    const int Cy = Ar.center().y();
    QPolygon Arrow;
    Arrow << QPoint(Cx - 4, Cy - 2) << QPoint(Cx + 4, Cy - 2) << QPoint(Cx, Cy + 3);
    P.setBrush(isEnabled() ? Theme.ButtonText : Theme.ButtonDisabledText);
    P.setPen(Qt::NoPen);
    P.drawPolygon(Arrow);

    if (hasFocus()) {
        QPen FocusPen(Theme.FocusBorder);
        FocusPen.setStyle(Qt::DashLine);
        P.setPen(FocusPen);
        P.setBrush(Qt::NoBrush);
        P.drawRect(R.adjusted(2, 2, -3, -3));
    }
}

QSize RibbonSplitButton::sizeHint() const
{
    QSize Size = RibbonButton::sizeHint();
    Size.setHeight(Size.height() + kSplitArrowHeight);
    return Size;
}
