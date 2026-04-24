#include "MainWindow.h"
#include "AppController.h"
#include "../ribbon/RibbonTheme.h"
#include <QLabel>
#include <QMenuBar>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("RibbonBar Demo");
    setupRibbon();

    // 占位中心区域
    auto *label = new QLabel("Central Widget Area", this);
    label->setAlignment(Qt::AlignCenter);
    label->setStyleSheet("background:#FFFFFF; color:#808080; font-size:18px;");
    setCentralWidget(label);
}

void MainWindow::setupRibbon()
{
    m_ribbonBar = new RibbonBar(this);
    menuBar()->hide();
    setMenuWidget(m_ribbonBar);
    m_ribbonBar->applyTheme(RibbonTheme::defaultTheme());

    m_controller = new AppController(m_ribbonBar, this);
}
