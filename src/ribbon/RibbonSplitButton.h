#pragma once
#include "RibbonButton.h"
#include <QMenu>

class RibbonSplitButton : public RibbonButton {
    Q_OBJECT

public:
    explicit RibbonSplitButton(const QIcon &Icon, const QString &Text,
                               QWidget *parent = nullptr);

    QMenu *menu() const;
    void   setMenu(QMenu *Menu);
    void   addMenuAction(QAction *Action);

signals:
    void mainClicked();
    void menuAboutToShow();

protected:
    void paintEvent(QPaintEvent *E) override;
    void mousePressEvent(QMouseEvent *E) override;
    void mouseReleaseEvent(QMouseEvent *E) override;
    QSize sizeHint() const override;

private:
    QMenu *MMenu        = nullptr;
    bool   MArrowPressed = false;

    QRect mainRect() const;
    QRect arrowRect() const;
};
