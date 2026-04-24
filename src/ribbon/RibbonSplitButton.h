#pragma once
#include "RibbonButton.h"
#include <QMenu>

class RibbonSplitButton : public RibbonButton {
    Q_OBJECT

public:
    explicit RibbonSplitButton(const QIcon &icon, const QString &text,
                               QWidget *parent = nullptr);

    QMenu *menu() const;
    void   setMenu(QMenu *menu);
    void   addMenuAction(QAction *action);

signals:
    void mainClicked();
    void menuAboutToShow();

protected:
    void paintEvent(QPaintEvent *e) override;
    void mousePressEvent(QMouseEvent *e) override;
    void mouseReleaseEvent(QMouseEvent *e) override;
    QSize sizeHint() const override;

private:
    QMenu *m_menu        = nullptr;
    bool   m_arrowPressed = false;

    QRect mainRect() const;
    QRect arrowRect() const;
};
