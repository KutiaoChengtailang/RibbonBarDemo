#pragma once
#include <QAbstractButton>
#include <QIcon>
#include <QPointer>
#include <QString>

class QAction;

class RibbonButton : public QAbstractButton {
    Q_OBJECT
    Q_PROPERTY(ButtonStyle buttonStyle READ buttonStyle WRITE setButtonStyle)
    Q_PROPERTY(QString shortcutKey READ shortcutKey WRITE setShortcutKey)

public:
    enum class ButtonStyle {
        LargeIcon,
        SmallIcon,
        IconOnly
    };
    Q_ENUM(ButtonStyle)

    explicit RibbonButton(QWidget *parent = nullptr);
    RibbonButton(const QIcon &Icon, const QString &Text,
                 ButtonStyle Style = ButtonStyle::LargeIcon,
                 QWidget *parent = nullptr);

    ButtonStyle buttonStyle() const;
    void        setButtonStyle(ButtonStyle Style);

    void    setShortcutKey(const QString &KeyHint);
    QString shortcutKey() const;

    QAction *action() const;
    void     setAction(QAction *Action);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

signals:
    void hovered();

protected:
    void paintEvent(QPaintEvent *E) override;
    void enterEvent(QEvent *E) override;
    void leaveEvent(QEvent *E) override;

private:
    ButtonStyle       MStyle   = ButtonStyle::LargeIcon;
    QString           MShortcutKey;
    bool              MHovered = false;
    QPointer<QAction> MAction;

    void syncFromAction();
};
