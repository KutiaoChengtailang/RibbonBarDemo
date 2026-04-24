#pragma once
#include <QWidget>
#include <QList>
#include <QColor>
#include <QIcon>

class RibbonButton;

class RibbonGroup : public QWidget {
    Q_OBJECT

public:
    explicit RibbonGroup(const QString &title, QWidget *parent = nullptr);

    QString title() const;
    void    setTitle(const QString &title);

    RibbonButton *addLargeButton(const QIcon &icon, const QString &text,
                                 const QString &tooltip = QString());
    RibbonButton *addSmallButton(const QIcon &icon, const QString &text,
                                 const QString &tooltip = QString());
    void addWidget(QWidget *widget);
    void addSeparator();

    void setColumnCount(int cols);
    int  columnCount() const;

    bool isCollapsed() const;
    void setCollapsed(bool collapsed);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

signals:
    void groupClicked(const QString &groupTitle);

protected:
    void paintEvent(QPaintEvent *e) override;

private:
    QString         m_title;
    QList<QWidget *> m_widgets;
    int             m_columnCount = 3;
    bool            m_collapsed   = false;

    static constexpr int TitleBarHeight = 20;
    static constexpr int Padding        = 4;

    void relayout();
};
