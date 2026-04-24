#pragma once
#include <QColor>
#include <QList>
#include <QString>
#include <QWidget>

class QMenu;
class RibbonApplicationButton;
class RibbonPage;
class RibbonTabBar;
class RibbonTheme;

class RibbonBar : public QWidget {
    Q_OBJECT
    Q_PROPERTY(bool minimized READ isMinimized WRITE setMinimized NOTIFY minimizedChanged)

public:
    explicit RibbonBar(QWidget *parent = nullptr);
    ~RibbonBar() override;

    RibbonPage *addPage(const QString &Name);
    RibbonPage *insertPage(int Index, const QString &Name);
    RibbonPage *addContextualPage(const QString &Name, const QColor &Color);
    void        removePage(int Index);
    RibbonPage *page(int Index) const;
    RibbonPage *pageByName(const QString &Name) const;
    int         pageCount() const;

    int         currentIndex() const;
    void        setCurrentIndex(int Index);
    RibbonPage *currentPage() const;

    void showContextualPage(const QString &Name);
    void hideContextualPage(const QString &Name);

    bool isMinimized() const;
    void setMinimized(bool Minimized);

    void         applyTheme(RibbonTheme *Theme);
    RibbonTheme *currentTheme() const;

    RibbonApplicationButton *applicationButton() const;
    void                     setApplicationMenu(QMenu *Menu);
    QMenu                   *applicationMenu() const;
    void                     setApplicationButtonText(const QString &Text);
    QString                  applicationButtonText() const;

    static constexpr int FullHeight    = 124;
    static constexpr int TabBarHeight  = 28;
    static constexpr int ContentHeight = 96;

signals:
    void currentPageChanged(int Index);
    void minimizedChanged(bool Minimized);
    void pageAdded(const QString &Name);
    void pageRemoved(const QString &Name);

protected:
    void paintEvent(QPaintEvent *e) override;
    void resizeEvent(QResizeEvent *e) override;
    QSize sizeHint() const override;

private:
    RibbonTabBar            *MTabBar      = nullptr;
    QWidget                 *MContentArea = nullptr;
    RibbonApplicationButton *MAppButton   = nullptr;
    QList<RibbonPage *>      MPages;
    RibbonTheme             *MTheme       = nullptr;
    bool                     MMinimized   = false;

    void setupLayout();
    void relayout();
    void updateContentVisibility();
};
