#include "RibbonButton.h"
#include "RibbonTheme.h"
#include <QAction>
#include <QFontMetrics>
#include <QPainter>
#include <QStyle>

RibbonButton::RibbonButton(QWidget *parent)
    : QAbstractButton(parent)
{
    setCursor(Qt::ArrowCursor);
    setFocusPolicy(Qt::StrongFocus);

    connect(this, &QAbstractButton::clicked, this, [this]() {
        if (MAction)
            MAction->trigger();
    });
}

RibbonButton::RibbonButton(const QIcon &Icon, const QString &Text,
                           ButtonStyle Style, QWidget *parent)
    : RibbonButton(parent)
{
    MStyle = Style;
    setIcon(Icon);
    setText(Text);
}

RibbonButton::ButtonStyle RibbonButton::buttonStyle() const { return MStyle; }

void RibbonButton::setButtonStyle(ButtonStyle Style)
{
    if (MStyle == Style)
        return;

    MStyle = Style;
    updateGeometry();
    update();
}

void RibbonButton::setShortcutKey(const QString &KeyHint)
{
    if (MShortcutKey == KeyHint)
        return;

    MShortcutKey = KeyHint;
    updateGeometry();
    update();
}

QString RibbonButton::shortcutKey() const { return MShortcutKey; }

QAction *RibbonButton::action() const { return MAction.data(); }

void RibbonButton::setAction(QAction *Action)
{
    if (MAction == Action)
        return;

    if (MAction)
        disconnect(MAction, nullptr, this, nullptr);

    MAction = Action;

    if (MAction) {
        connect(MAction, &QAction::changed, this, &RibbonButton::syncFromAction);
        connect(MAction, &QObject::destroyed, this, [this]() {
            MAction = nullptr;
            syncFromAction();
        });
    }

    syncFromAction();
}

void RibbonButton::syncFromAction()
{
    if (!MAction) {
        setText(QString());
        setIcon(QIcon());
        setEnabled(true);
        setToolTip(QString());
        setStatusTip(QString());
        setWhatsThis(QString());
        setShortcutKey(QString());
        setCheckable(false);
        setChecked(false);
        updateGeometry();
        update();
        return;
    }

    setText(MAction->text());
    setIcon(MAction->icon());
    setEnabled(MAction->isEnabled());
    setCheckable(MAction->isCheckable());
    setChecked(MAction->isChecked());
    setToolTip(MAction->toolTip().isEmpty() ? MAction->text() : MAction->toolTip());
    setStatusTip(MAction->statusTip());
    setWhatsThis(MAction->whatsThis());
    setShortcutKey(MAction->shortcut().toString(QKeySequence::NativeText));
    updateGeometry();
    update();
}

void RibbonButton::enterEvent(QEvent *E)
{
    MHovered = true;
    update();
    emit hovered();
    QAbstractButton::enterEvent(E);
}

void RibbonButton::leaveEvent(QEvent *E)
{
    MHovered = false;
    update();
    QAbstractButton::leaveEvent(E);
}

void RibbonButton::paintEvent(QPaintEvent *)
{
    const auto &Theme = RibbonTheme::resolve(this);

    QPainter P(this);
    P.setRenderHint(QPainter::Antialiasing, false);

    const QRect R = rect();
    QColor Background = Qt::transparent;
    QColor Border     = Theme.ButtonBorder;
    QColor TextColor  = isEnabled() ? Theme.ButtonText : Theme.ButtonDisabledText;

    if (isDown()) {
        Background = Theme.ButtonPressBackground;
        Border     = Theme.ButtonHoverBorder;
    } else if (isChecked()) {
        Background = Theme.ButtonCheckedBackground;
        Border     = Theme.ButtonHoverBorder;
    } else if (MHovered || underMouse()) {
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

    if (MStyle == ButtonStyle::LargeIcon) {
        const int IconSize = Theme.LargeIconSize;
        const int IconX    = (R.width() - IconSize) / 2;
        const int IconY    = Theme.Padding + 2;

        if (!icon().isNull()) {
            icon().paint(&P, IconX, IconY, IconSize, IconSize,
                         Qt::AlignCenter, isEnabled() ? QIcon::Normal : QIcon::Disabled);
        }

        QRect TextRect(Theme.Padding,
                       IconY + IconSize + Theme.Padding,
                       R.width() - Theme.Padding * 2,
                       R.height() - IconY - IconSize - Theme.Padding * 2);
        P.drawText(TextRect, Qt::AlignHCenter | Qt::AlignTop | Qt::TextWordWrap, text());
    } else if (MStyle == ButtonStyle::SmallIcon) {
        const int IconSize = Theme.SmallIconSize;
        const int IconY    = (R.height() - IconSize) / 2;
        const int IconX    = Theme.Padding;

        if (!icon().isNull()) {
            icon().paint(&P, IconX, IconY, IconSize, IconSize,
                         Qt::AlignCenter, isEnabled() ? QIcon::Normal : QIcon::Disabled);
        }

        QRect TextRect(IconX + IconSize + Theme.Padding,
                       0,
                       R.width() - IconSize - Theme.Padding * 3,
                       R.height());
        P.drawText(TextRect, Qt::AlignVCenter | Qt::AlignLeft, text());
    } else {
        const int IconSize = Theme.SmallIconSize;
        const int IconX    = (R.width() - IconSize) / 2;
        const int IconY    = (R.height() - IconSize) / 2;

        if (!icon().isNull()) {
            icon().paint(&P, IconX, IconY, IconSize, IconSize,
                         Qt::AlignCenter, isEnabled() ? QIcon::Normal : QIcon::Disabled);
        }
    }

    if (hasFocus()) {
        QPen FocusPen(Theme.FocusBorder);
        FocusPen.setStyle(Qt::DashLine);
        P.setPen(FocusPen);
        P.setBrush(Qt::NoBrush);
        P.drawRect(R.adjusted(2, 2, -3, -3));
    }
}

QSize RibbonButton::sizeHint() const
{
    const auto &Theme = RibbonTheme::resolve(this);
    QFontMetrics Fm(Theme.ButtonFont);

    if (MStyle == ButtonStyle::LargeIcon) {
        const int MinimumWidth = Theme.LargeButtonWidth;
        const int TextWidth    = qMax(MinimumWidth - Theme.Padding * 2,
                                      Fm.horizontalAdvance(text()) + Theme.Padding * 2);
        return QSize(qMax(MinimumWidth, TextWidth), Theme.ContentHeight - Theme.GroupTitleHeight - Theme.Padding);
    }

    if (MStyle == ButtonStyle::IconOnly) {
        const int Edge = Theme.SmallIconSize + Theme.Padding * 2;
        return QSize(Edge, Edge);
    }

    const int Width = qMax(Theme.SmallButtonMinWidth,
                           Fm.horizontalAdvance(text()) + Theme.SmallIconSize + Theme.Padding * 4);
    return QSize(Width, Theme.SmallButtonHeight);
}

QSize RibbonButton::minimumSizeHint() const { return sizeHint(); }
