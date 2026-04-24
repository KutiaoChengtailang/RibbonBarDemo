#include "RibbonApplicationButton.h"
#include "RibbonTheme.h"
#include <QAction>
#include <QMenu>
#include <QMouseEvent>
#include <QPainter>

RibbonApplicationButton::RibbonApplicationButton(QWidget *parent)
    : QAbstractButton(parent)
{
    setText(QString::fromUtf8("文件"));
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::StrongFocus);
}

QMenu *RibbonApplicationButton::menu() const { return MMenu; }
void   RibbonApplicationButton::setMenu(QMenu *Menu) { MMenu = Menu; }

void RibbonApplicationButton::addQuickAccessAction(QAction *Action)
{
    if (!Action || MQuickActions.contains(Action))
        return;

    MQuickActions.append(Action);
}

void RibbonApplicationButton::removeQuickAccessAction(QAction *Action)
{
    MQuickActions.removeOne(Action);
}

QList<QAction *> RibbonApplicationButton::quickAccessActions() const
{
    return MQuickActions;
}

void RibbonApplicationButton::mousePressEvent(QMouseEvent *E)
{
    QAbstractButton::mousePressEvent(E);

    if (E->button() != Qt::LeftButton)
        return;

    if (MMenu) {
        emit menuRequested();
        MMenu->popup(mapToGlobal(QPoint(0, height())));
        return;
    }

    if (!MQuickActions.isEmpty()) {
        auto *FallbackMenu = new QMenu(this);
        FallbackMenu->addActions(MQuickActions);
        connect(FallbackMenu, &QMenu::aboutToHide, FallbackMenu, &QObject::deleteLater);
        FallbackMenu->popup(mapToGlobal(QPoint(0, height())));
    }
}

void RibbonApplicationButton::paintEvent(QPaintEvent *)
{
    const auto &Theme = RibbonTheme::resolve(this);

    QPainter P(this);
    P.setRenderHint(QPainter::Antialiasing, false);

    const QColor Bg = isDown() ? Theme.ButtonPressBackground
                               : (underMouse() ? Theme.AppButtonHover : Theme.AppButtonBackground);
    P.fillRect(rect(), Bg);
    P.setPen(Theme.AppButtonText);
    P.setFont(Theme.TabFont);
    P.drawText(rect(), Qt::AlignCenter, text());

    if (hasFocus()) {
        QPen FocusPen(Theme.FocusBorder);
        FocusPen.setStyle(Qt::DashLine);
        P.setPen(FocusPen);
        P.setBrush(Qt::NoBrush);
        P.drawRect(rect().adjusted(2, 2, -3, -3));
    }
}

QSize RibbonApplicationButton::sizeHint() const
{
    const auto &Theme = RibbonTheme::resolve(this);
    return QSize(Theme.ApplicationButtonWidth, Theme.TabHeight);
}
