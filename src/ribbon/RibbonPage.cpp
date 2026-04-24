#include "RibbonPage.h"
#include "RibbonGroup.h"
#include <QPainter>

RibbonPage::RibbonPage(const QString &name, QWidget *parent)
    : QWidget(parent), m_name(name)
{
    setAutoFillBackground(false);
}

QString RibbonPage::name() const { return m_name; }
void    RibbonPage::setName(const QString &name) { m_name = name; }

RibbonGroup *RibbonPage::addGroup(const QString &title)
{
    auto *g = new RibbonGroup(title, this);
    m_groups.append(g);
    g->show();
    relayout();
    return g;
}

RibbonGroup *RibbonPage::insertGroup(int index, const QString &title)
{
    auto *g = new RibbonGroup(title, this);
    m_groups.insert(index, g);
    g->show();
    relayout();
    return g;
}

void RibbonPage::removeGroup(RibbonGroup *group)
{
    m_groups.removeOne(group);
    group->deleteLater();
    relayout();
}

RibbonGroup *RibbonPage::group(int index) const
{
    if (index < 0 || index >= m_groups.size()) return nullptr;
    return m_groups[index];
}

int RibbonPage::groupCount() const { return m_groups.size(); }

bool   RibbonPage::isContextual() const { return m_contextual; }
void   RibbonPage::setContextual(bool c) { m_contextual = c; }
QColor RibbonPage::contextualColor() const { return m_contextualColor; }
void   RibbonPage::setContextualColor(const QColor &c) { m_contextualColor = c; }

void RibbonPage::relayout()
{
    int x = 4;
    for (auto *g : m_groups) {
        QSize s = g->sizeHint();
        g->setGeometry(x, 0, s.width(), height());
        x += s.width() + 2;
    }
}

void RibbonPage::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
    relayout();
}

void RibbonPage::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.fillRect(rect(), QColor(0xF0, 0xF0, 0xF0));
}
