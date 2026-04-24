#include "RibbonPage.h"
#include "RibbonGroup.h"
#include "RibbonTheme.h"
#include <QPainter>

RibbonPage::RibbonPage(const QString &Name, QWidget *parent)
    : QWidget(parent), MName(Name)
{
    setAutoFillBackground(false);
}

QString RibbonPage::name() const { return MName; }

void RibbonPage::setName(const QString &Name)
{
    if (MName == Name)
        return;

    MName = Name;
    update();
}

RibbonGroup *RibbonPage::addGroup(const QString &Title)
{
    return insertGroup(MGroups.size(), Title);
}

RibbonGroup *RibbonPage::insertGroup(int Index, const QString &Title)
{
    Index = qBound(0, Index, MGroups.size());

    auto *G = new RibbonGroup(Title, this);
    MGroups.insert(Index, G);
    G->show();
    relayout();
    return G;
}

void RibbonPage::removeGroup(RibbonGroup *Group)
{
    if (!Group)
        return;

    MGroups.removeOne(Group);
    Group->deleteLater();
    relayout();
}

RibbonGroup *RibbonPage::group(int Index) const
{
    if (Index < 0 || Index >= MGroups.size())
        return nullptr;

    return MGroups[Index];
}

int RibbonPage::groupCount() const { return MGroups.size(); }

RibbonGroup *RibbonPage::groupByTitle(const QString &Title) const
{
    for (auto *G : MGroups) {
        if (G->title() == Title)
            return G;
    }
    return nullptr;
}

bool RibbonPage::isContextual() const { return MContextual; }
void RibbonPage::setContextual(bool Contextual) { MContextual = Contextual; }
QColor RibbonPage::contextualColor() const { return MContextualColor; }
void RibbonPage::setContextualColor(const QColor &Color) { MContextualColor = Color; }

void RibbonPage::relayout()
{
    const auto &Theme = RibbonTheme::resolve(this);
    int X = Theme.Padding;

    for (auto *G : MGroups) {
        const QSize S = G->sizeHint();
        G->setGeometry(X, 0, S.width(), height());
        X += S.width() + Theme.Padding / 2;
    }
}

void RibbonPage::resizeEvent(QResizeEvent *E)
{
    QWidget::resizeEvent(E);
    relayout();
}

void RibbonPage::paintEvent(QPaintEvent *)
{
    QPainter P(this);
    P.fillRect(rect(), RibbonTheme::resolve(this).ContentBackground);
}
