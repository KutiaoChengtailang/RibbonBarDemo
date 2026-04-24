#pragma once
#include <QColor>
#include <QFont>
#include <QString>

struct RibbonThemeData {
    // Tab 栏
    QColor tabBarBackground    = QColor(0x2B, 0x57, 0x9A);
    QColor tabBarText          = Qt::white;
    QColor tabActiveBackground = QColor(0xF0, 0xF0, 0xF0);
    QColor tabActiveText       = QColor(0x2B, 0x57, 0x9A);
    QColor tabHoverBackground  = QColor(0x3A, 0x6E, 0xBF);

    // 内容区
    QColor contentBackground = QColor(0xF0, 0xF0, 0xF0);
    QColor groupBorder       = QColor(0xC8, 0xC8, 0xC8);
    QColor groupTitleText    = QColor(0x60, 0x60, 0x60);

    // 按钮交互
    QColor buttonHoverBackground   = QColor(0xC7, 0xDE, 0xF8);
    QColor buttonHoverBorder       = QColor(0x70, 0xB0, 0xE0);
    QColor buttonPressBackground   = QColor(0x9B, 0xC9, 0xF5);
    QColor buttonCheckedBackground = QColor(0xB5, 0xD5, 0xF5);
    QColor buttonDisabledText      = QColor(0xA0, 0xA0, 0xA0);

    // 应用程序按钮
    QColor appButtonBackground = QColor(0x2B, 0x57, 0x9A);
    QColor appButtonHover      = QColor(0x3A, 0x6E, 0xBF);
    QColor appButtonText       = Qt::white;

    // 上下文 Tab 标识色
    QColor contextColor1 = QColor(0xFF, 0x8C, 0x00); // 橙色
    QColor contextColor2 = QColor(0x00, 0x7A, 0x33); // 绿色
    QColor contextColor3 = QColor(0x8B, 0x00, 0x8B); // 紫色

    // 字体
    QFont tabFont        = QFont("Segoe UI", 9);
    QFont buttonFont     = QFont("Segoe UI", 8);
    QFont groupTitleFont = QFont("Segoe UI", 7);

    // 尺寸（px）
    int tabHeight         = 28;
    int contentHeight     = 92;
    int largeButtonWidth  = 56;
    int smallButtonHeight = 22;
    int groupMinWidth     = 60;
    int separatorWidth    = 6;
};

class RibbonTheme {
public:
    static RibbonTheme *defaultTheme();
    static RibbonTheme *darkTheme();
    static RibbonTheme *lightTheme();

    explicit RibbonTheme(const RibbonThemeData &data = RibbonThemeData());

    const RibbonThemeData &data() const;
    void setData(const RibbonThemeData &data);

    void    loadStyleSheet(const QString &qssPath);
    QString styleSheet() const;
    void    apply(QWidget *ribbonBar) const;

private:
    RibbonThemeData m_data;
    QString         m_styleSheet;
};
