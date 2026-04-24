#pragma once
#include <QWidget>
#include <QList>
#include <QColor>

class RibbonPage;
class RibbonTabBar;
class RibbonApplicationButton;
class RibbonTheme;

class RibbonBar : public QWidget {
    Q_OBJECT
    Q_PROPERTY(bool minimized READ isMinimized WRITE setMinimized NOTIFY minimizedChanged)

public:
    explicit RibbonBar(QWidget *parent = nullptr);
    ~RibbonBar() override;

    // Page 管理
    RibbonPage *addPage(const QString &name);
    RibbonPage *insertPage(int index, const QString &name);
    RibbonPage *addContextualPage(const QString &name, const QColor &color);
    void        removePage(int index);
    RibbonPage *page(int index) const;
    RibbonPage *pageByName(const QString &name) const;
    int         pageCount() const;

    // 当前 Tab
    int         currentIndex() const;
    void        setCurrentIndex(int index);
    RibbonPage *currentPage() const;

    // 上下文 Tab
    void showContextualPage(const QString &name);
    void hideContextualPage(const QString &name);

    // 折叠
    bool isMinimized() const;
    void setMinimized(bool minimized);

    // 主题
    void         applyTheme(RibbonTheme *theme);
    RibbonTheme *currentTheme() const;

    RibbonApplicationButton *applicationButton() const;

    static constexpr int FullHeight    = 120;
    static constexpr int TabBarHeight  = 28;
    static constexpr int ContentHeight = 92;

signals:
    void currentPageChanged(int index);
    void minimizedChanged(bool minimized);
    void pageAdded(const QString &name);
    void pageRemoved(const QString &name);

protected:
    void paintEvent(QPaintEvent *e) override;
    void resizeEvent(QResizeEvent *e) override;
    QSize sizeHint() const override;

private:
    RibbonTabBar            *m_tabBar      = nullptr;
    QWidget                 *m_contentArea = nullptr;
    RibbonApplicationButton *m_appButton   = nullptr;
    QList<RibbonPage *>      m_pages;
    RibbonTheme             *m_theme       = nullptr;
    bool                     m_minimized   = false;

    void setupLayout();
    void updateContentVisibility();
};
