#pragma once
#include <QIcon>
#include <QList>
#include <QString>
#include <QWidget>

class QAction;
class QMenu;
class QMouseEvent;
class RibbonButton;
class RibbonSplitButton;

class RibbonGroup : public QWidget {
    Q_OBJECT

public:
    explicit RibbonGroup(const QString &Title, QWidget *parent = nullptr);

    QString title() const;
    void    setTitle(const QString &Title);

    RibbonButton *addLargeButton(const QIcon &Icon, const QString &Text,
                                 const QString &Tooltip = QString());
    RibbonButton *addSmallButton(const QIcon &Icon, const QString &Text,
                                 const QString &Tooltip = QString());
    RibbonButton *addLargeAction(QAction *Action);
    RibbonButton *addSmallAction(QAction *Action);
    RibbonSplitButton *addLargeSplitButton(QAction *Action, QMenu *Menu = nullptr);
    void addWidget(QWidget *Widget);
    void addLargeWidget(QWidget *Widget);
    void addSeparator();

    void setColumnCount(int Cols);
    int  columnCount() const;

    bool isCollapsed() const;
    void setCollapsed(bool Collapsed);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

signals:
    void groupClicked(const QString &GroupTitle);

protected:
    void paintEvent(QPaintEvent *e) override;
    void mousePressEvent(QMouseEvent *E) override;

private:
    enum class ItemKind {
        Large,
        Small,
        Custom,
        LargeCustom,
        Separator
    };

    struct LayoutItem {
        QWidget *Widget = nullptr;
        ItemKind Kind   = ItemKind::Small;
    };

    QString           MTitle;
    QList<LayoutItem> MItems;
    int               MColumnCount = 3;
    bool              MCollapsed   = false;

    void relayout();
    void appendItem(QWidget *Widget, ItemKind Kind);
    int  measuredWidth() const;
};
