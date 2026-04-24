#include "RibbonGroup.h"
#include "RibbonButton.h"
#include "RibbonSplitButton.h"
#include "RibbonTheme.h"
#include <QAction>
#include <QMouseEvent>
#include <QPainter>

RibbonGroup::RibbonGroup(const QString &Title, QWidget *parent)
    : QWidget(parent), MTitle(Title)
{
    setAutoFillBackground(false);
}

QString RibbonGroup::title() const { return MTitle; }

void RibbonGroup::setTitle(const QString &Title)
{
    if (MTitle == Title)
        return;

    MTitle = Title;
    update();
}

RibbonButton *RibbonGroup::addLargeButton(const QIcon &Icon, const QString &Text,
                                          const QString &Tooltip)
{
    auto *Btn = new RibbonButton(Icon, Text, RibbonButton::ButtonStyle::LargeIcon, this);
    if (!Tooltip.isEmpty())
        Btn->setToolTip(Tooltip);

    appendItem(Btn, ItemKind::Large);
    return Btn;
}

RibbonButton *RibbonGroup::addSmallButton(const QIcon &Icon, const QString &Text,
                                          const QString &Tooltip)
{
    auto *Btn = new RibbonButton(Icon, Text, RibbonButton::ButtonStyle::SmallIcon, this);
    if (!Tooltip.isEmpty())
        Btn->setToolTip(Tooltip);

    appendItem(Btn, ItemKind::Small);
    return Btn;
}

RibbonButton *RibbonGroup::addLargeAction(QAction *Action)
{
    auto *Button = addLargeButton(Action ? Action->icon() : QIcon(),
                                  Action ? Action->text() : QString(),
                                  Action ? Action->toolTip() : QString());
    Button->setAction(Action);
    return Button;
}

RibbonButton *RibbonGroup::addSmallAction(QAction *Action)
{
    auto *Button = addSmallButton(Action ? Action->icon() : QIcon(),
                                  Action ? Action->text() : QString(),
                                  Action ? Action->toolTip() : QString());
    Button->setAction(Action);
    return Button;
}

RibbonSplitButton *RibbonGroup::addLargeSplitButton(QAction *Action, QMenu *Menu)
{
    auto *Button = new RibbonSplitButton(Action ? Action->icon() : QIcon(),
                                         Action ? Action->text() : QString(),
                                         this);
    Button->setMenu(Menu);
    Button->setAction(Action);
    appendItem(Button, ItemKind::Large);
    return Button;
}

void RibbonGroup::addWidget(QWidget *Widget)
{
    if (!Widget)
        return;

    appendItem(Widget, ItemKind::Custom);
}

void RibbonGroup::addLargeWidget(QWidget *Widget)
{
    if (!Widget)
        return;

    appendItem(Widget, ItemKind::LargeCustom);
}

void RibbonGroup::addSeparator()
{
    auto *Sep = new QWidget(this);
    Sep->setFixedWidth(RibbonTheme::resolve(this).SeparatorWidth);
    Sep->setObjectName("RibbonSeparator");
    appendItem(Sep, ItemKind::Separator);
}

void RibbonGroup::setColumnCount(int Cols)
{
    const int Normalized = qMax(1, Cols);
    if (MColumnCount == Normalized)
        return;

    MColumnCount = Normalized;
    relayout();
}

int RibbonGroup::columnCount() const { return MColumnCount; }
bool RibbonGroup::isCollapsed() const { return MCollapsed; }

void RibbonGroup::setCollapsed(bool Collapsed)
{
    if (MCollapsed == Collapsed)
        return;

    MCollapsed = Collapsed;
    for (const auto &Item : MItems) {
        if (Item.Widget)
            Item.Widget->setVisible(!Collapsed);
    }

    updateGeometry();
    update();
}

void RibbonGroup::relayout()
{
    const auto &Theme = RibbonTheme::resolve(this);
    const int Rows = qMax(1, MColumnCount);

    if (MCollapsed)
        return;

    const int ContentHeight = qMax(0, height() - Theme.GroupTitleHeight - Theme.Padding * 2);
    int X = Theme.Padding;

    QList<QWidget *> BufferedSmallItems;
    auto FlushSmallItems = [&]() {
        if (BufferedSmallItems.isEmpty())
            return;

        int ColumnWidth = 0;
        for (auto *Widget : BufferedSmallItems)
            ColumnWidth = qMax(ColumnWidth, Widget->sizeHint().width());

        ColumnWidth = qMax(ColumnWidth, Theme.SmallButtonMinWidth);

        int Row = 0;
        int ColX = X;
        for (auto *Widget : BufferedSmallItems) {
            const int Y = Theme.Padding + Row * (Theme.SmallButtonHeight + Theme.Padding);
            Widget->setGeometry(ColX, Y, ColumnWidth, Theme.SmallButtonHeight);

            ++Row;
            if (Row >= Rows) {
                Row = 0;
                ColX += ColumnWidth + Theme.Padding;
            }
        }

        const int ColumnsUsed = (BufferedSmallItems.size() + Rows - 1) / Rows;
        X += ColumnsUsed * (ColumnWidth + Theme.Padding);
        BufferedSmallItems.clear();
    };

    for (const auto &Item : MItems) {
        if (!Item.Widget)
            continue;

        switch (Item.Kind) {
        case ItemKind::Small:
            BufferedSmallItems.append(Item.Widget);
            break;
        case ItemKind::Separator:
            FlushSmallItems();
            Item.Widget->setGeometry(X, Theme.Padding, Theme.SeparatorWidth, ContentHeight);
            X += Theme.SeparatorWidth + Theme.Padding;
            break;
        case ItemKind::Large:
        case ItemKind::LargeCustom:
        case ItemKind::Custom: {
            FlushSmallItems();
            const QSize Preferred = Item.Widget->sizeHint();
            const int WidgetWidth = qMax(Preferred.width(), Theme.GroupMinWidth);
            const int WidgetHeight = (Item.Kind == ItemKind::Custom)
                                         ? qMin(Preferred.height() > 0 ? Preferred.height() : ContentHeight, ContentHeight)
                                         : ContentHeight;
            const int Y = Theme.Padding + (ContentHeight - WidgetHeight) / 2;
            Item.Widget->setGeometry(X, Y, WidgetWidth, WidgetHeight);
            X += WidgetWidth + Theme.Padding;
            break;
        }
        }
    }

    FlushSmallItems();
    updateGeometry();
    update();
}

void RibbonGroup::appendItem(QWidget *Widget, ItemKind Kind)
{
    Widget->setParent(this);
    Widget->show();
    LayoutItem Item;
    Item.Widget = Widget;
    Item.Kind = Kind;
    MItems.append(Item);
    relayout();
}

int RibbonGroup::measuredWidth() const
{
    const auto &Theme = RibbonTheme::resolve(this);
    const int Rows = qMax(1, MColumnCount);
    int Width = Theme.Padding;
    int BufferedSmallCount = 0;
    int BufferedSmallWidth = 0;

    auto FlushSmallItems = [&]() {
        if (BufferedSmallCount == 0)
            return;

        const int ColumnsUsed = (BufferedSmallCount + Rows - 1) / Rows;
        Width += ColumnsUsed * (qMax(BufferedSmallWidth, Theme.SmallButtonMinWidth) + Theme.Padding);
        BufferedSmallCount = 0;
        BufferedSmallWidth = 0;
    };

    for (const auto &Item : MItems) {
        if (!Item.Widget)
            continue;

        switch (Item.Kind) {
        case ItemKind::Small:
            ++BufferedSmallCount;
            BufferedSmallWidth = qMax(BufferedSmallWidth, Item.Widget->sizeHint().width());
            break;
        case ItemKind::Separator:
            FlushSmallItems();
            Width += Theme.SeparatorWidth + Theme.Padding;
            break;
        case ItemKind::Large:
        case ItemKind::LargeCustom:
        case ItemKind::Custom:
            FlushSmallItems();
            Width += qMax(Item.Widget->sizeHint().width(), Theme.GroupMinWidth) + Theme.Padding;
            break;
        }
    }

    FlushSmallItems();
    return Width;
}

void RibbonGroup::paintEvent(QPaintEvent *)
{
    const auto &Theme = RibbonTheme::resolve(this);

    QPainter P(this);
    const QRect R = rect();

    P.setPen(Theme.GroupBorder);
    P.drawLine(R.right(), R.top() + Theme.Padding,
               R.right(), R.bottom() - Theme.GroupTitleHeight - Theme.Padding);

    QRect TitleRect(0, R.height() - Theme.GroupTitleHeight, R.width(), Theme.GroupTitleHeight);
    P.setPen(Theme.GroupTitleText);
    P.setFont(Theme.GroupTitleFont);
    P.drawText(TitleRect, Qt::AlignCenter, MTitle);
}

void RibbonGroup::mousePressEvent(QMouseEvent *E)
{
    if (E->button() == Qt::LeftButton)
        emit groupClicked(MTitle);

    QWidget::mousePressEvent(E);
}

QSize RibbonGroup::sizeHint() const
{
    const auto &Theme = RibbonTheme::resolve(this);

    if (MCollapsed)
        return QSize(Theme.GroupMinWidth, Theme.ContentHeight);

    return QSize(qMax(measuredWidth(), Theme.GroupMinWidth), Theme.ContentHeight);
}

QSize RibbonGroup::minimumSizeHint() const { return sizeHint(); }
