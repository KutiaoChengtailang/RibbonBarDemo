#include "MainWindow.h"
#include "AppController.h"
#include "../ribbon/RibbonManager.h"
#include "../ribbon/RibbonTheme.h"
#include <QLabel>
#include <QMenuBar>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("RibbonBar Demo");
    setupRibbon();

    auto *Label = new QLabel("Central Widget Area", this);
    Label->setAlignment(Qt::AlignCenter);
    Label->setStyleSheet("background:#FFFFFF; color:#808080; font-size:18px;");
    setCentralWidget(Label);
}

RibbonManager *MainWindow::ribbonManager() const
{
    return MRibbonMgr;
}

void MainWindow::setupRibbon()
{
    MRibbonBar = new RibbonBar(this);
    menuBar()->hide();
    setMenuWidget(MRibbonBar);
    MRibbonBar->applyTheme(RibbonTheme::defaultTheme());

    MRibbonMgr  = new RibbonManager(MRibbonBar, this);
    MController = new AppController(MRibbonMgr, this);
}
