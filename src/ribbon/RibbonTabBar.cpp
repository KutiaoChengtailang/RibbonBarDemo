#include "RibbonTabBar.h"
#include "RibbonTheme.h"
#include <QFontMetrics>
#include <QMouseEvent>
#include <QPainter>

RibbonTabBar::RibbonTabBar(QWidget *parent) : QWidget(parent)
{
    setCursor(Qt::ArrowCursor);
}

int RibbonTabBar::addTab(const QString &Name)
{
    return insertTab(MTabs.size(), Name);
}

int RibbonTabBar::insertTab(int Index, const QString &Name)
{
    RibbonTabInfo Info;
    Info.Name = Name;

    Index = normalizedInsertIndex(Index);
    MTabs.insert(Index, Info);

    if (MCurrentIndex < 0)
        MCurrentIndex = Index;
    else if (Index <= MCurrentIndex)
        ++MCurrentIndex;

    update();
    return Index;
}

int RibbonTabBar::addContextualTab(const QString &Name, const QColor &Color)
{
    return insertContextualTab(MTabs.size(), Name, Color);
}

int RibbonTabBar::insertContextualTab(int Index, const QString &Name, const QColor &Color)
{
    RibbonTabInfo Info;
    Info.Name            = Name;
    Info.Contextual      = true;
    Info.ContextualColor = Color;
    Info.Visible         = false;

    Index = normalizedInsertIndex(Index);
    MTabs.insert(Index, Info);

    if (MCurrentIndex >= 0 && Index <= MCurrentIndex)
        ++MCurrentIndex;

    update();
    return Index;
}

void RibbonTabBar::removeTab(int Index)
{
    if (Index < 0 || Index >= MTabs.size())
        return;

    const bool RemovedCurrent = (Index == MCurrentIndex);
    MTabs.removeAt(Index);

    if (MTabs.isEmpty()) {
        MCurrentIndex = -1;
    } else if (RemovedCurrent) {
        const int Fallback = nextVisibleTabFrom(qMin(Index, MTabs.size() - 1));
        if (MCurrentIndex != Fallback) {
            MCurrentIndex = Fallback;
            emit currentChanged(MCurrentIndex);
        }
    } else if (Index < MCurrentIndex) {
        --MCurrentIndex;
    }

    update();
}

void RibbonTabBar::setTabVisible(int Index, bool Visible)
{
    if (Index < 0 || Index >= MTabs.size())
        return;

    if (MTabs[Index].Visible == Visible)
        return;

    MTabs[Index].Visible = Visible;

    if (!Visible && Index == MCurrentIndex) {
        const int Fallback = nextVisibleTabFrom(Index);
        if (Fallback != MCurrentIndex) {
            MCurrentIndex = Fallback;
            emit currentChanged(MCurrentIndex);
        }
    } else if (Visible && MCurrentIndex < 0) {
        MCurrentIndex = Index;
        emit currentChanged(MCurrentIndex);
    }

    update();
}

bool RibbonTabBar::isTabVisible(int Index) const
{
    return Index >= 0 && Index < MTabs.size() && MTabs[Index].Visible;
}

int RibbonTabBar::currentIndex() const { return MCurrentIndex; }

void RibbonTabBar::setCurrentIndex(int Index)
{
    if (Index < 0 || Index >= MTabs.size() || !MTabs[Index].Visible || Index == MCurrentIndex)
        return;

    MCurrentIndex = Index;
    update();
    emit currentChanged(Index);
}

QString RibbonTabBar::tabName(int Index) const
{
    if (Index < 0 || Index >= MTabs.size())
        return {};

    return MTabs[Index].Name;
}

int RibbonTabBar::tabCount() const { return MTabs.size(); }

int RibbonTabBar::firstVisibleTab() const
{
    for (int I = 0; I < MTabs.size(); ++I) {
        if (MTabs[I].Visible)
            return I;
    }

    return -1;
}

QRect RibbonTabBar::tabRect(int Index) const
{
    const auto &Theme = RibbonTheme::resolve(this);
    QFontMetrics Fm(Theme.TabFont);
    int X = 0;

    for (int I = 0; I < MTabs.size(); ++I) {
        if (!MTabs[I].Visible)
            continue;

        const int W = Fm.horizontalAdvance(MTabs[I].Name) + Theme.TabPadding * 2;
        if (I == Index)
            return QRect(X, 0, W, Theme.TabHeight);

        X += W;
    }

    return {};
}

int RibbonTabBar::tabAtPos(const QPoint &Pos) const
{
    const auto &Theme = RibbonTheme::resolve(this);
    QFontMetrics Fm(Theme.TabFont);
    int X = 0;

    for (int I = 0; I < MTabs.size(); ++I) {
        if (!MTabs[I].Visible)
            continue;

        const int W = Fm.horizontalAdvance(MTabs[I].Name) + Theme.TabPadding * 2;
        if (QRect(X, 0, W, Theme.TabHeight).contains(Pos))
            return I;

        X += W;
    }

    return -1;
}

int RibbonTabBar::normalizedInsertIndex(int Index) const
{
    if (Index < 0)
        return 0;
    if (Index > MTabs.size())
        return MTabs.size();
    return Index;
}

int RibbonTabBar::nextVisibleTabFrom(int Index) const
{
    if (MTabs.isEmpty())
        return -1;

    for (int I = Index; I < MTabs.size(); ++I) {
        if (MTabs[I].Visible)
            return I;
    }

    for (int I = Index - 1; I >= 0; --I) {
        if (MTabs[I].Visible)
            return I;
    }

    return -1;
}

void RibbonTabBar::paintEvent(QPaintEvent *)
{
    const auto &Theme = RibbonTheme::resolve(this);

    QPainter P(this);
    P.fillRect(rect(), Theme.TabBarBackground);
    P.setFont(Theme.TabFont);

    int X = 0;
    for (int I = 0; I < MTabs.size(); ++I) {
        if (!MTabs[I].Visible)
            continue;

        QRect R = tabRect(I);
        R.moveLeft(X);

        if (I == MCurrentIndex) {
            P.fillRect(R, Theme.TabActiveBackground);
            P.setPen(Theme.TabActiveText);
        } else {
            if (MTabs[I].Contextual) {
                P.fillRect(QRect(R.x(), R.bottom() - 3, R.width(), 3), MTabs[I].ContextualColor);
            }
            P.setPen(Theme.TabBarText);
        }

        P.drawText(R, Qt::AlignCenter, MTabs[I].Name);
        X += R.width();
    }
}

void RibbonTabBar::mousePressEvent(QMouseEvent *E)
{
    const int Idx = tabAtPos(E->pos());
    if (Idx >= 0 && E->button() == Qt::LeftButton)
        setCurrentIndex(Idx);

    QWidget::mousePressEvent(E);
}

void RibbonTabBar::mouseDoubleClickEvent(QMouseEvent *E)
{
    const int Idx = tabAtPos(E->pos());
    if (Idx >= 0 && E->button() == Qt::LeftButton)
        emit tabDoubleClicked(Idx);

    QWidget::mouseDoubleClickEvent(E);
}

QSize RibbonTabBar::sizeHint() const
{
    const auto &Theme = RibbonTheme::resolve(this);
    return QSize(400, Theme.TabHeight);
}
