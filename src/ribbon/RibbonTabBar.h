#pragma once
#include <QColor>
#include <QList>
#include <QString>
#include <QWidget>

struct RibbonTabInfo {
    QString Name;
    bool    Contextual      = false;
    QColor  ContextualColor = Qt::transparent;
    bool    Visible         = true;
};

class RibbonTabBar : public QWidget {
    Q_OBJECT

public:
    explicit RibbonTabBar(QWidget *parent = nullptr);

    int  addTab(const QString &Name);
    int  insertTab(int Index, const QString &Name);
    int  addContextualTab(const QString &Name, const QColor &Color);
    int  insertContextualTab(int Index, const QString &Name, const QColor &Color);
    void removeTab(int Index);
    void setTabVisible(int Index, bool Visible);
    bool isTabVisible(int Index) const;

    int     currentIndex() const;
    void    setCurrentIndex(int Index);
    QString tabName(int Index) const;
    int     tabCount() const;
    int     firstVisibleTab() const;

signals:
    void currentChanged(int Index);
    void tabDoubleClicked(int Index);

protected:
    void paintEvent(QPaintEvent *e) override;
    void mousePressEvent(QMouseEvent *e) override;
    void mouseDoubleClickEvent(QMouseEvent *e) override;
    QSize sizeHint() const override;

private:
    QList<RibbonTabInfo> MTabs;
    int                  MCurrentIndex = -1;

    QRect tabRect(int Index) const;
    int   tabAtPos(const QPoint &Pos) const;
    int   normalizedInsertIndex(int Index) const;
    int   nextVisibleTabFrom(int Index) const;
};
