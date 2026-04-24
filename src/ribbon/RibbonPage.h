#pragma once
#include <QColor>
#include <QList>
#include <QString>
#include <QWidget>

class RibbonGroup;

class RibbonPage : public QWidget {
    Q_OBJECT

public:
    explicit RibbonPage(const QString &Name, QWidget *parent = nullptr);

    QString name() const;
    void    setName(const QString &Name);

    RibbonGroup *addGroup(const QString &Title);
    RibbonGroup *insertGroup(int Index, const QString &Title);
    void         removeGroup(RibbonGroup *Group);
    RibbonGroup *group(int Index) const;
    RibbonGroup *groupByTitle(const QString &Title) const;
    int          groupCount() const;

    bool   isContextual() const;
    void   setContextual(bool Contextual);
    QColor contextualColor() const;
    void   setContextualColor(const QColor &Color);

protected:
    void resizeEvent(QResizeEvent *E) override;
    void paintEvent(QPaintEvent *E) override;

private:
    QString              MName;
    QList<RibbonGroup *> MGroups;
    bool                 MContextual = false;
    QColor               MContextualColor;

    void relayout();
};
