#pragma once
#include <QAbstractButton>
#include <QIcon>
#include <QString>

class RibbonButton : public QAbstractButton {
    Q_OBJECT
    Q_PROPERTY(ButtonStyle buttonStyle READ buttonStyle WRITE setButtonStyle)

public:
    enum class ButtonStyle {
        LargeIcon,  // 32x32 图标 + 文字在下方
        SmallIcon,  // 16x16 图标 + 文字在右侧
        IconOnly    // 仅图标，无文字
    };
    Q_ENUM(ButtonStyle)

    explicit RibbonButton(QWidget *parent = nullptr);
    RibbonButton(const QIcon &icon, const QString &text,
                 ButtonStyle style = ButtonStyle::LargeIcon,
                 QWidget *parent = nullptr);

    ButtonStyle buttonStyle() const;
    void        setButtonStyle(ButtonStyle style);

    void    setShortcutKey(const QString &keyHint);
    QString shortcutKey() const;

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

signals:
    void hovered();

protected:
    void paintEvent(QPaintEvent *e) override;
    void enterEvent(QEvent *e) override;
    void leaveEvent(QEvent *e) override;

private:
    ButtonStyle m_style   = ButtonStyle::LargeIcon;
    QString     m_shortcutKey;
    bool        m_hovered = false;
};
