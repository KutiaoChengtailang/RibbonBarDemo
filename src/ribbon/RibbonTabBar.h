#pragma once
#include <QWidget>
#include <QList>
#include <QString>
#include <QColor>

struct RibbonTabInfo {
    QString name;
    bool    contextual      = false;
    QColor  contextualColor = Qt::transparent;
    bool    visible         = true;
};

class RibbonTabBar : public QWidget {
    Q_OBJECT

public:
    explicit RibbonTabBar(QWidget *parent = nullptr);

    int  addTab(const QString &name);
    int  addContextualTab(const QString &name, const QColor &color);
    void removeTab(int index);
    void setTabVisible(int index, bool visible);

    int     currentIndex() const;
    void    setCurrentIndex(int index);
    QString tabName(int index) const;
    int     tabCount() const;

signals:
    void currentChanged(int index);
    void tabDoubleClicked(int index);

protected:
    void paintEvent(QPaintEvent *e) override;
    void mousePressEvent(QMouseEvent *e) override;
    void mouseDoubleClickEvent(QMouseEvent *e) override;
    QSize sizeHint() const override;

private:
    QList<RibbonTabInfo> m_tabs;
    int                  m_currentIndex = 0;

    QRect tabRect(int index) const;
    int   tabAtPos(const QPoint &pos) const;

    static constexpr int TabHeight  = 28;
    static constexpr int TabPadding = 12;
};
