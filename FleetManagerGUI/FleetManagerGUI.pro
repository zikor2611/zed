QT += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET = FleetManagerGUI
TEMPLATE = app

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    vehicule.cpp

HEADERS += \
    mainwindow.h \
    vehicule.h

FORMS +=

RESOURCES += \
    resources.qrc

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

# Compiler flags
COMPILER_FLAGS = -Wall -Wextra
GCC_VERSION = $$system(g++ -dumpversion)
greaterThan(GCC_VERSION, 5.0): QMAKE_CXXFLAGS += $$COMPILER_FLAGS
