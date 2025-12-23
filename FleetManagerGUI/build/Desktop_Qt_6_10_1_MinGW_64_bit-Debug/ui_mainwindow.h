/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QTabWidget *tabWidget;
    QWidget *vehiclesTab;
    QVBoxLayout *verticalLayout_2;
    QLabel *vehiclesLabel;
    QPushButton *addVehicleButton;
    QSpacerItem *verticalSpacer_2;
    QWidget *aboutTab;
    QVBoxLayout *verticalLayout_3;
    QLabel *aboutLabel;
    QSpacerItem *verticalSpacer_3;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        tabWidget = new QTabWidget(centralwidget);
        tabWidget->setObjectName("tabWidget");
        vehiclesTab = new QWidget();
        vehiclesTab->setObjectName("vehiclesTab");
        verticalLayout_2 = new QVBoxLayout(vehiclesTab);
        verticalLayout_2->setObjectName("verticalLayout_2");
        vehiclesLabel = new QLabel(vehiclesTab);
        vehiclesLabel->setObjectName("vehiclesLabel");

        verticalLayout_2->addWidget(vehiclesLabel);

        addVehicleButton = new QPushButton(vehiclesTab);
        addVehicleButton->setObjectName("addVehicleButton");

        verticalLayout_2->addWidget(addVehicleButton);

        verticalSpacer_2 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_2->addItem(verticalSpacer_2);

        tabWidget->addTab(vehiclesTab, QString());
        aboutTab = new QWidget();
        aboutTab->setObjectName("aboutTab");
        verticalLayout_3 = new QVBoxLayout(aboutTab);
        verticalLayout_3->setObjectName("verticalLayout_3");
        aboutLabel = new QLabel(aboutTab);
        aboutLabel->setObjectName("aboutLabel");

        verticalLayout_3->addWidget(aboutLabel);

        verticalSpacer_3 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_3->addItem(verticalSpacer_3);

        tabWidget->addTab(aboutTab, QString());

        verticalLayout->addWidget(tabWidget);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Fleet Manager", nullptr));
        vehiclesLabel->setText(QCoreApplication::translate("MainWindow", "Manage your fleet vehicles here.", nullptr));
        addVehicleButton->setText(QCoreApplication::translate("MainWindow", "Add Vehicle", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(vehiclesTab), QCoreApplication::translate("MainWindow", "Vehicles", nullptr));
        aboutLabel->setText(QCoreApplication::translate("MainWindow", "Fleet Manager GUI v1.0", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(aboutTab), QCoreApplication::translate("MainWindow", "About", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
