#pragma once
#include <QColor>
#include <QFont>
#include <QString>

class QWidget;

struct RibbonThemeData {
    QColor TabBarBackground    = QColor(0x2B, 0x57, 0x9A);
    QColor TabBarText          = Qt::white;
    QColor TabActiveBackground = QColor(0xF0, 0xF0, 0xF0);
    QColor TabActiveText       = QColor(0x2B, 0x57, 0x9A);
    QColor TabHoverBackground  = QColor(0x3A, 0x6E, 0xBF);

    QColor ContentBackground = QColor(0xF0, 0xF0, 0xF0);
    QColor GroupBorder       = QColor(0xC8, 0xC8, 0xC8);
    QColor GroupTitleText    = QColor(0x60, 0x60, 0x60);
    QColor ButtonText        = Qt::black;
    QColor ButtonBorder      = QColor(0xD0, 0xD0, 0xD0);
    QColor FocusBorder       = QColor(0x2B, 0x57, 0x9A);

    QColor ButtonHoverBackground   = QColor(0xC7, 0xDE, 0xF8);
    QColor ButtonHoverBorder       = QColor(0x70, 0xB0, 0xE0);
    QColor ButtonPressBackground   = QColor(0x9B, 0xC9, 0xF5);
    QColor ButtonCheckedBackground = QColor(0xB5, 0xD5, 0xF5);
    QColor ButtonDisabledText      = QColor(0xA0, 0xA0, 0xA0);

    QColor AppButtonBackground = QColor(0x2B, 0x57, 0x9A);
    QColor AppButtonHover      = QColor(0x3A, 0x6E, 0xBF);
    QColor AppButtonText       = Qt::white;

    QColor ContextColor1 = QColor(0xFF, 0x8C, 0x00);
    QColor ContextColor2 = QColor(0x00, 0x7A, 0x33);
    QColor ContextColor3 = QColor(0x8B, 0x00, 0x8B);

    QFont TabFont        = QFont("Segoe UI", 9);
    QFont ButtonFont     = QFont("Segoe UI", 8);
    QFont GroupTitleFont = QFont("Segoe UI", 7);

    int TabHeight              = 28;
    int ContentHeight          = 96;
    int LargeButtonWidth       = 72;
    int SmallButtonHeight      = 22;
    int SmallButtonMinWidth    = 72;
    int GroupMinWidth          = 60;
    int SeparatorWidth         = 6;
    int LargeIconSize          = 32;
    int SmallIconSize          = 16;
    int ApplicationButtonWidth = 60;
    int GroupTitleHeight       = 18;
    int Padding                = 4;
    int TabPadding             = 12;
};

class RibbonTheme {
public:
    static RibbonTheme *defaultTheme();
    static RibbonTheme *darkTheme();
    static RibbonTheme *lightTheme();
    static const RibbonThemeData &resolve(const QWidget *widget);

    explicit RibbonTheme(const RibbonThemeData &Data = RibbonThemeData());

    const RibbonThemeData &data() const;
    void setData(const RibbonThemeData &Data);

    void    loadStyleSheet(const QString &QssPath);
    QString styleSheet() const;
    void    apply(QWidget *RibbonBarPtr) const;

private:
    RibbonThemeData MData;
    QString         MStyleSheet;
};
