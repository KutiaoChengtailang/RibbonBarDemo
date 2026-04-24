#pragma once
#include <QMainWindow>
#include "../ribbon/RibbonBar.h"

class AppController;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    RibbonBar     *m_ribbonBar = nullptr;
    AppController *m_controller = nullptr;

    void setupRibbon();
};
