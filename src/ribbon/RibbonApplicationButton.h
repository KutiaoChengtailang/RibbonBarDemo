#pragma once
#include <QAbstractButton>
#include <QList>
#include <QMenu>

class RibbonApplicationButton : public QAbstractButton {
    Q_OBJECT

public:
    explicit RibbonApplicationButton(QWidget *parent = nullptr);

    QMenu *menu() const;
    void   setMenu(QMenu *Menu);

    void            addQuickAccessAction(QAction *Action);
    void            removeQuickAccessAction(QAction *Action);
    QList<QAction *> quickAccessActions() const;

signals:
    void menuRequested();

protected:
    void paintEvent(QPaintEvent *E) override;
    void mousePressEvent(QMouseEvent *E) override;
    QSize sizeHint() const override;

private:
    QMenu           *MMenu = nullptr;
    QList<QAction *> MQuickActions;
};
