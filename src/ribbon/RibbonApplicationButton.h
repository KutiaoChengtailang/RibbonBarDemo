#pragma once
#include <QAbstractButton>
#include <QList>
#include <QMenu>

class RibbonApplicationButton : public QAbstractButton {
    Q_OBJECT

public:
    explicit RibbonApplicationButton(QWidget *parent = nullptr);

    QMenu *menu() const;
    void   setMenu(QMenu *menu);

    void            addQuickAccessAction(QAction *action);
    void            removeQuickAccessAction(QAction *action);
    QList<QAction *> quickAccessActions() const;

signals:
    void menuRequested();

protected:
    void paintEvent(QPaintEvent *e) override;
    void mousePressEvent(QMouseEvent *e) override;
    QSize sizeHint() const override;

private:
    QMenu           *m_menu = nullptr;
    QList<QAction *> m_quickActions;
};
