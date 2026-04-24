#include "RibbonManager.h"
#include "RibbonBar.h"
#include "RibbonButton.h"
#include "RibbonGroup.h"
#include "RibbonPage.h"
#include "RibbonSplitButton.h"

RibbonManager::RibbonManager(RibbonBar *Ribbon, QObject *parent)
    : QObject(parent), MRibbon(Ribbon)
{}

RibbonPage *RibbonManager::page(const QString &Name)
{
    RibbonPage *P = MRibbon->pageByName(Name);
    if (!P)
        P = MRibbon->addPage(Name);
    return P;
}

RibbonPage *RibbonManager::contextualPage(const QString &Name, const QColor &Color)
{
    RibbonPage *P = MRibbon->pageByName(Name);
    if (!P)
        P = MRibbon->addContextualPage(Name, Color);
    return P;
}

void RibbonManager::showContextualPage(const QString &Name)
{
    MRibbon->showContextualPage(Name);
}

void RibbonManager::hideContextualPage(const QString &Name)
{
    MRibbon->hideContextualPage(Name);
}

RibbonGroup *RibbonManager::group(const QString &PageName, const QString &GroupTitle)
{
    RibbonPage *P = this->page(PageName);
    RibbonGroup *G = P->groupByTitle(GroupTitle);
    if (!G)
        G = P->addGroup(GroupTitle);
    return G;
}

RibbonButton *RibbonManager::addAction(const QString &PageName,
                                       const QString &GroupTitle,
                                       QAction       *Action,
                                       bool           Large)
{
    RibbonGroup *G = this->group(PageName, GroupTitle);
    return Large ? G->addLargeAction(Action) : G->addSmallAction(Action);
}

RibbonSplitButton *RibbonManager::addSplitButton(const QString &PageName,
                                                  const QString &GroupTitle,
                                                  QAction       *Action,
                                                  QMenu         *Menu)
{
    RibbonGroup *G = this->group(PageName, GroupTitle);
    return G->addLargeSplitButton(Action, Menu);
}

RibbonBar *RibbonManager::ribbonBar() const
{
    return MRibbon;
}
