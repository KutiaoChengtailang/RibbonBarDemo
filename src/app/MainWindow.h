#pragma once
#include <QMainWindow>
#include "../ribbon/RibbonBar.h"

class AppController;
class RibbonManager;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

    /** 返回 RibbonManager，外部模块可通过它动态添加 Tab 页和 Action。 */
    RibbonManager *ribbonManager() const;

private:
    RibbonBar     *MRibbonBar   = nullptr;
    RibbonManager *MRibbonMgr   = nullptr;
    AppController *MController  = nullptr;

    void setupRibbon();
};
