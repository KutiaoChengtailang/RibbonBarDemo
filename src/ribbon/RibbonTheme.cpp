#include "RibbonTheme.h"
#include "RibbonBar.h"
#include <QFile>
#include <QWidget>

RibbonTheme::RibbonTheme(const RibbonThemeData &Data) : MData(Data) {}

const RibbonThemeData &RibbonTheme::data() const { return MData; }
void RibbonTheme::setData(const RibbonThemeData &Data) { MData = Data; }

void RibbonTheme::loadStyleSheet(const QString &QssPath)
{
    QFile F(QssPath);
    if (F.open(QIODevice::ReadOnly | QIODevice::Text))
        MStyleSheet = QString::fromUtf8(F.readAll());
}

QString RibbonTheme::styleSheet() const { return MStyleSheet; }

void RibbonTheme::apply(QWidget *RibbonBarPtr) const
{
    if (!MStyleSheet.isEmpty())
        RibbonBarPtr->setStyleSheet(MStyleSheet);
}

RibbonTheme *RibbonTheme::defaultTheme()
{
    static RibbonTheme T;
    return &T;
}

RibbonTheme *RibbonTheme::darkTheme()
{
    static RibbonTheme T([]() {
        RibbonThemeData D;
        D.TabBarBackground       = QColor(0x1E, 0x1E, 0x1E);
        D.TabBarText             = QColor(0xCC, 0xCC, 0xCC);
        D.TabActiveBackground    = QColor(0x2D, 0x2D, 0x2D);
        D.TabActiveText          = QColor(0xFF, 0xFF, 0xFF);
        D.ContentBackground      = QColor(0x2D, 0x2D, 0x2D);
        D.GroupBorder            = QColor(0x3F, 0x3F, 0x3F);
        D.GroupTitleText         = QColor(0x99, 0x99, 0x99);
        D.ButtonText             = QColor(0xF2, 0xF2, 0xF2);
        D.ButtonBorder           = QColor(0x4A, 0x4A, 0x4A);
        D.ButtonHoverBackground  = QColor(0x3A, 0x47, 0x5A);
        D.ButtonHoverBorder      = QColor(0x5B, 0x8C, 0xC7);
        D.ButtonPressBackground  = QColor(0x2E, 0x5D, 0x92);
        D.ButtonCheckedBackground = QColor(0x45, 0x66, 0x8A);
        D.ButtonDisabledText     = QColor(0x70, 0x70, 0x70);
        D.AppButtonBackground    = QColor(0x1E, 0x1E, 0x1E);
        D.AppButtonHover         = QColor(0x2E, 0x5D, 0x92);
        D.FocusBorder            = QColor(0x7D, 0xB4, 0xF0);
        return D;
    }());
    return &T;
}

RibbonTheme *RibbonTheme::lightTheme()
{
    static RibbonTheme T([]() {
        RibbonThemeData D;
        D.TabBarBackground    = QColor(0xE8, 0xEE, 0xF9);
        D.TabBarText          = QColor(0x2B, 0x57, 0x9A);
        D.TabActiveBackground = Qt::white;
        D.TabActiveText       = QColor(0x2B, 0x57, 0x9A);
        D.ContentBackground   = Qt::white;
        D.GroupBorder         = QColor(0xD5, 0xDA, 0xE5);
        D.GroupTitleText      = QColor(0x5F, 0x6B, 0x7A);
        D.ButtonBorder        = QColor(0xD3, 0xDB, 0xE6);
        return D;
    }());
    return &T;
}

const RibbonThemeData &RibbonTheme::resolve(const QWidget *widget)
{
    const QWidget *Current = widget;
    while (Current) {
        auto *RibbonBarPtr = qobject_cast<const RibbonBar *>(Current);
        if (RibbonBarPtr && RibbonBarPtr->currentTheme())
            return RibbonBarPtr->currentTheme()->data();
        Current = Current->parentWidget();
    }

    return RibbonTheme::defaultTheme()->data();
}
