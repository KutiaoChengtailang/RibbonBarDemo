#include "RibbonTheme.h"
#include <QFile>
#include <QWidget>

RibbonTheme::RibbonTheme(const RibbonThemeData &data) : m_data(data) {}

const RibbonThemeData &RibbonTheme::data() const { return m_data; }
void RibbonTheme::setData(const RibbonThemeData &data) { m_data = data; }

void RibbonTheme::loadStyleSheet(const QString &qssPath)
{
    QFile f(qssPath);
    if (f.open(QIODevice::ReadOnly | QIODevice::Text))
        m_styleSheet = QString::fromUtf8(f.readAll());
}

QString RibbonTheme::styleSheet() const { return m_styleSheet; }

void RibbonTheme::apply(QWidget *ribbonBar) const
{
    if (!m_styleSheet.isEmpty())
        ribbonBar->setStyleSheet(m_styleSheet);
}

RibbonTheme *RibbonTheme::defaultTheme()
{
    static RibbonTheme t;
    return &t;
}

RibbonTheme *RibbonTheme::darkTheme()
{
    static RibbonTheme t([]() {
        RibbonThemeData d;
        d.tabBarBackground    = QColor(0x1E, 0x1E, 0x1E);
        d.tabBarText          = QColor(0xCC, 0xCC, 0xCC);
        d.tabActiveBackground = QColor(0x2D, 0x2D, 0x2D);
        d.tabActiveText       = QColor(0xFF, 0xFF, 0xFF);
        d.contentBackground   = QColor(0x2D, 0x2D, 0x2D);
        d.groupBorder         = QColor(0x3F, 0x3F, 0x3F);
        d.groupTitleText      = QColor(0x99, 0x99, 0x99);
        return d;
    }());
    return &t;
}

RibbonTheme *RibbonTheme::lightTheme()
{
    static RibbonTheme t([]() {
        RibbonThemeData d;
        d.tabBarBackground    = QColor(0xE8, 0xEE, 0xF9);
        d.tabBarText          = QColor(0x2B, 0x57, 0x9A);
        d.tabActiveBackground = Qt::white;
        d.contentBackground   = Qt::white;
        return d;
    }());
    return &t;
}
