#include "RibbonBar.h"
#include "RibbonTabBar.h"
#include "RibbonPage.h"
#include "RibbonApplicationButton.h"
#include "RibbonTheme.h"
#include <QPainter>
#include <QResizeEvent>

RibbonBar::RibbonBar(QWidget *parent) : QWidget(parent)
{
    setFixedHeight(FullHeight);
    setupLayout();
}

RibbonBar::~RibbonBar() = default;

void RibbonBar::setupLayout()
{
    m_appButton = new RibbonApplicationButton(this);
    m_appButton->setGeometry(0, 0, 60, TabBarHeight);

    m_tabBar = new RibbonTabBar(this);
    m_tabBar->setGeometry(60, 0, width() - 60, TabBarHeight);

    m_contentArea = new QWidget(this);
    m_contentArea->setGeometry(0, TabBarHeight, width(), ContentHeight);
    m_contentArea->setAutoFillBackground(false);

    connect(m_tabBar, &RibbonTabBar::currentChanged, this, [this](int idx) {
        for (int i = 0; i < m_pages.size(); ++i)
            m_pages[i]->setVisible(i == idx);
        emit currentPageChanged(idx);
    });

    connect(m_tabBar, &RibbonTabBar::tabDoubleClicked, this, [this](int) {
        setMinimized(!m_minimized);
    });
}

RibbonPage *RibbonBar::addPage(const QString &name)
{
    auto *page = new RibbonPage(name, m_contentArea);
    page->setGeometry(0, 0, m_contentArea->width(), ContentHeight);
    page->setVisible(m_pages.isEmpty());
    m_pages.append(page);
    m_tabBar->addTab(name);
    emit pageAdded(name);
    return page;
}

RibbonPage *RibbonBar::insertPage(int index, const QString &name)
{
    auto *page = new RibbonPage(name, m_contentArea);
    page->setGeometry(0, 0, m_contentArea->width(), ContentHeight);
    page->setVisible(false);
    m_pages.insert(index, page);
    m_tabBar->addTab(name); // simplified: append tab
    emit pageAdded(name);
    return page;
}

RibbonPage *RibbonBar::addContextualPage(const QString &name, const QColor &color)
{
    auto *page = new RibbonPage(name, m_contentArea);
    page->setGeometry(0, 0, m_contentArea->width(), ContentHeight);
    page->setContextual(true);
    page->setContextualColor(color);
    page->setVisible(false);
    m_pages.append(page);
    int idx = m_tabBar->addContextualTab(name, color);
    Q_UNUSED(idx)
    emit pageAdded(name);
    return page;
}

void RibbonBar::removePage(int index)
{
    if (index < 0 || index >= m_pages.size()) return;
    QString name = m_pages[index]->name();
    m_pages[index]->deleteLater();
    m_pages.removeAt(index);
    m_tabBar->removeTab(index);
    emit pageRemoved(name);
}

RibbonPage *RibbonBar::page(int index) const
{
    if (index < 0 || index >= m_pages.size()) return nullptr;
    return m_pages[index];
}

RibbonPage *RibbonBar::pageByName(const QString &name) const
{
    for (auto *p : m_pages)
        if (p->name() == name) return p;
    return nullptr;
}

int RibbonBar::pageCount() const { return m_pages.size(); }

int RibbonBar::currentIndex() const { return m_tabBar->currentIndex(); }

void RibbonBar::setCurrentIndex(int index)
{
    m_tabBar->setCurrentIndex(index);
}

RibbonPage *RibbonBar::currentPage() const
{
    return page(m_tabBar->currentIndex());
}

void RibbonBar::showContextualPage(const QString &name)
{
    for (int i = 0; i < m_pages.size(); ++i) {
        if (m_pages[i]->name() == name && m_pages[i]->isContextual()) {
            m_tabBar->setTabVisible(i, true);
            m_tabBar->setCurrentIndex(i);
            break;
        }
    }
}

void RibbonBar::hideContextualPage(const QString &name)
{
    for (int i = 0; i < m_pages.size(); ++i) {
        if (m_pages[i]->name() == name && m_pages[i]->isContextual()) {
            m_tabBar->setTabVisible(i, false);
            if (m_tabBar->currentIndex() == i)
                m_tabBar->setCurrentIndex(0);
            break;
        }
    }
}

bool RibbonBar::isMinimized() const { return m_minimized; }

void RibbonBar::setMinimized(bool minimized)
{
    if (m_minimized == minimized) return;
    m_minimized = minimized;
    updateContentVisibility();
    setFixedHeight(minimized ? TabBarHeight : FullHeight);
    emit minimizedChanged(minimized);
}

void RibbonBar::updateContentVisibility()
{
    m_contentArea->setVisible(!m_minimized);
}

void RibbonBar::applyTheme(RibbonTheme *theme)
{
    m_theme = theme;
    if (theme) theme->apply(this);
    update();
}

RibbonTheme *RibbonBar::currentTheme() const { return m_theme; }

RibbonApplicationButton *RibbonBar::applicationButton() const { return m_appButton; }

void RibbonBar::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.fillRect(QRect(0, 0, width(), TabBarHeight), QColor(0x2B, 0x57, 0x9A));
    p.fillRect(QRect(0, TabBarHeight, width(), ContentHeight), QColor(0xF0, 0xF0, 0xF0));
}

void RibbonBar::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
    m_tabBar->setGeometry(60, 0, width() - 60, TabBarHeight);
    m_contentArea->setGeometry(0, TabBarHeight, width(), ContentHeight);
    for (auto *pg : m_pages)
        pg->resize(m_contentArea->width(), ContentHeight);
}

QSize RibbonBar::sizeHint() const
{
    return QSize(800, m_minimized ? TabBarHeight : FullHeight);
}
