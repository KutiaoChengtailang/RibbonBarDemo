#pragma once
#include <QWidget>
#include <QList>
#include <QColor>

class RibbonGroup;

class RibbonPage : public QWidget {
    Q_OBJECT

public:
    explicit RibbonPage(const QString &name, QWidget *parent = nullptr);

    QString name() const;
    void    setName(const QString &name);

    RibbonGroup *addGroup(const QString &title);
    RibbonGroup *insertGroup(int index, const QString &title);
    void         removeGroup(RibbonGroup *group);
    RibbonGroup *group(int index) const;
    int          groupCount() const;

    bool   isContextual() const;
    void   setContextual(bool contextual);
    QColor contextualColor() const;
    void   setContextualColor(const QColor &color);

protected:
    void resizeEvent(QResizeEvent *e) override;
    void paintEvent(QPaintEvent *e) override;

private:
    QString              m_name;
    QList<RibbonGroup *> m_groups;
    bool                 m_contextual = false;
    QColor               m_contextualColor;

    void relayout();
};
