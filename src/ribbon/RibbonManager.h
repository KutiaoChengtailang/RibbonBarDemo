#pragma once
#include <QColor>
#include <QIcon>
#include <QObject>
#include <QString>

class QAction;
class QMenu;
class RibbonBar;
class RibbonButton;
class RibbonGroup;
class RibbonPage;
class RibbonSplitButton;

class RibbonManager : public QObject {
    Q_OBJECT

public:
    explicit RibbonManager(RibbonBar *Ribbon, QObject *parent = nullptr);

    RibbonPage *page(const QString &Name);
    RibbonPage *contextualPage(const QString &Name, const QColor &Color = QColor(0, 120, 215));

    void showContextualPage(const QString &Name);
    void hideContextualPage(const QString &Name);

    RibbonGroup *group(const QString &PageName, const QString &GroupTitle);

    RibbonButton *addAction(const QString &PageName,
                            const QString &GroupTitle,
                            QAction       *Action,
                            bool           Large = true);

    RibbonSplitButton *addSplitButton(const QString &PageName,
                                      const QString &GroupTitle,
                                      QAction       *Action,
                                      QMenu         *Menu = nullptr);

    RibbonBar *ribbonBar() const;

private:
    RibbonBar *MRibbon;
};
