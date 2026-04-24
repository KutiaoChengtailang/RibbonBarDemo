QT       += core gui widgets
TARGET    = RibbonBarDemo
TEMPLATE  = app
CONFIG   += c++14

SOURCES += \
    src/main.cpp \
    src/app/MainWindow.cpp \
    src/app/AppController.cpp \
    src/ribbon/RibbonBar.cpp \
    src/ribbon/RibbonTabBar.cpp \
    src/ribbon/RibbonPage.cpp \
    src/ribbon/RibbonGroup.cpp \
    src/ribbon/RibbonButton.cpp \
    src/ribbon/RibbonSplitButton.cpp \
    src/ribbon/RibbonApplicationButton.cpp \
    src/ribbon/RibbonTheme.cpp \
    src/ribbon/RibbonManager.cpp

HEADERS += \
    src/app/MainWindow.h \
    src/app/AppController.h \
    src/ribbon/RibbonBar.h \
    src/ribbon/RibbonTabBar.h \
    src/ribbon/RibbonPage.h \
    src/ribbon/RibbonGroup.h \
    src/ribbon/RibbonButton.h \
    src/ribbon/RibbonSplitButton.h \
    src/ribbon/RibbonApplicationButton.h \
    src/ribbon/RibbonTheme.h \
    src/ribbon/RibbonManager.h

RESOURCES += resources/ribbon_icons.qrc
