#include "RibbonBar.h"
#include "RibbonApplicationButton.h"
#include "RibbonPage.h"
#include "RibbonTabBar.h"
#include "RibbonTheme.h"
#include <QMenu>
#include <QPainter>
#include <QResizeEvent>

RibbonBar::RibbonBar(QWidget *parent) : QWidget(parent)
{
    MTheme = RibbonTheme::defaultTheme();
    setupLayout();
}

RibbonBar::~RibbonBar() = default;

void RibbonBar::setupLayout()
{
    MAppButton = new RibbonApplicationButton(this);
    MTabBar = new RibbonTabBar(this);

    MContentArea = new QWidget(this);
    MContentArea->setAutoFillBackground(false);

    connect(MTabBar, &RibbonTabBar::currentChanged, this, [this](int Idx) {
        updateContentVisibility();
        emit currentPageChanged(Idx);
    });

    connect(MTabBar, &RibbonTabBar::tabDoubleClicked, this, [this](int) {
        setMinimized(!MMinimized);
    });

    relayout();
}

RibbonPage *RibbonBar::addPage(const QString &Name)
{
    return insertPage(MPages.size(), Name);
}

RibbonPage *RibbonBar::insertPage(int Index, const QString &Name)
{
    Index = qBound(0, Index, MPages.size());

    auto *Page = new RibbonPage(Name, MContentArea);
    Page->setVisible(false);
    MPages.insert(Index, Page);
    MTabBar->insertTab(Index, Name);

    if (MTabBar->currentIndex() < 0)
        MTabBar->setCurrentIndex(Index);

    relayout();
    updateContentVisibility();
    emit pageAdded(Name);
    return Page;
}

RibbonPage *RibbonBar::addContextualPage(const QString &Name, const QColor &Color)
{
    auto *Page = new RibbonPage(Name, MContentArea);
    Page->setContextual(true);
    Page->setContextualColor(Color);
    Page->setVisible(false);

    MPages.append(Page);
    MTabBar->addContextualTab(Name, Color);
    relayout();
    updateContentVisibility();
    emit pageAdded(Name);
    return Page;
}

void RibbonBar::removePage(int Index)
{
    if (Index < 0 || Index >= MPages.size())
        return;

    const QString Name = MPages[Index]->name();
    MPages[Index]->deleteLater();
    MPages.removeAt(Index);
    MTabBar->removeTab(Index);
    relayout();
    updateContentVisibility();
    emit pageRemoved(Name);
}

RibbonPage *RibbonBar::page(int Index) const
{
    if (Index < 0 || Index >= MPages.size())
        return nullptr;

    return MPages[Index];
}

RibbonPage *RibbonBar::pageByName(const QString &Name) const
{
    for (auto *P : MPages) {
        if (P->name() == Name)
            return P;
    }

    return nullptr;
}

int RibbonBar::pageCount() const { return MPages.size(); }

int RibbonBar::currentIndex() const { return MTabBar->currentIndex(); }

void RibbonBar::setCurrentIndex(int Index)
{
    MTabBar->setCurrentIndex(Index);
}

RibbonPage *RibbonBar::currentPage() const
{
    return page(MTabBar->currentIndex());
}

void RibbonBar::showContextualPage(const QString &Name)
{
    for (int I = 0; I < MPages.size(); ++I) {
        if (MPages[I]->name() == Name && MPages[I]->isContextual()) {
            MTabBar->setTabVisible(I, true);
            MTabBar->setCurrentIndex(I);
            updateContentVisibility();
            break;
        }
    }
}

void RibbonBar::hideContextualPage(const QString &Name)
{
    for (int I = 0; I < MPages.size(); ++I) {
        if (MPages[I]->name() == Name && MPages[I]->isContextual()) {
            MTabBar->setTabVisible(I, false);
            const int Fallback = MTabBar->firstVisibleTab();
            if (Fallback >= 0)
                MTabBar->setCurrentIndex(Fallback);
            updateContentVisibility();
            break;
        }
    }
}

bool RibbonBar::isMinimized() const { return MMinimized; }

void RibbonBar::setMinimized(bool Minimized)
{
    if (MMinimized == Minimized)
        return;

    MMinimized = Minimized;
    relayout();
    updateContentVisibility();
    emit minimizedChanged(Minimized);
}

void RibbonBar::applyTheme(RibbonTheme *Theme)
{
    MTheme = Theme ? Theme : RibbonTheme::defaultTheme();
    MTheme->apply(this);
    relayout();
    updateContentVisibility();
    update();
}

RibbonTheme *RibbonBar::currentTheme() const { return MTheme; }

RibbonApplicationButton *RibbonBar::applicationButton() const { return MAppButton; }

void RibbonBar::setApplicationMenu(QMenu *Menu)
{
    MAppButton->setMenu(Menu);
}

QMenu *RibbonBar::applicationMenu() const
{
    return MAppButton->menu();
}

void RibbonBar::setApplicationButtonText(const QString &Text)
{
    MAppButton->setText(Text);
    MAppButton->update();
}

QString RibbonBar::applicationButtonText() const
{
    return MAppButton->text();
}

void RibbonBar::relayout()
{
    const auto &Theme = currentTheme()->data();
    const int TotalHeight = MMinimized ? Theme.TabHeight : Theme.TabHeight + Theme.ContentHeight;

    setFixedHeight(TotalHeight);
    MAppButton->setGeometry(0, 0, Theme.ApplicationButtonWidth, Theme.TabHeight);
    MTabBar->setGeometry(Theme.ApplicationButtonWidth, 0,
                         qMax(0, width() - Theme.ApplicationButtonWidth),
                         Theme.TabHeight);
    MContentArea->setGeometry(0, Theme.TabHeight, width(), Theme.ContentHeight);

    for (auto *Pg : MPages)
        Pg->setGeometry(0, 0, MContentArea->width(), Theme.ContentHeight);
}

void RibbonBar::updateContentVisibility()
{
    const int Current = MTabBar->currentIndex();
    MContentArea->setVisible(!MMinimized);

    for (int I = 0; I < MPages.size(); ++I) {
        const bool Visible = !MMinimized && I == Current && MTabBar->isTabVisible(I);
        MPages[I]->setVisible(Visible);
    }
}

void RibbonBar::paintEvent(QPaintEvent *)
{
    const auto &Theme = currentTheme()->data();

    QPainter P(this);
    P.fillRect(QRect(0, 0, width(), Theme.TabHeight), Theme.TabBarBackground);
    if (!MMinimized)
        P.fillRect(QRect(0, Theme.TabHeight, width(), Theme.ContentHeight), Theme.ContentBackground);
}

void RibbonBar::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
    relayout();
}

QSize RibbonBar::sizeHint() const
{
    const auto &Theme = currentTheme()->data();
    return QSize(900, MMinimized ? Theme.TabHeight : Theme.TabHeight + Theme.ContentHeight);
}
