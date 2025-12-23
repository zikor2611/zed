#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QLabel>
#include <QTableWidget>
#include <QCloseEvent>
#include <vector>
#include "vehicule.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onAddVoiture();
    void onAddMoto();
    void onAddCamion();
    void onDisplayGarage();
    void onClearInputs();
    void onRemoveVehicle();
    void onTableDoubleClicked(int row, int column);
    void onSearchTextChanged(const QString &text);
    void onFilterChanged(int index);
    void onEditSelected();

private:
    void setupUI();
    void setupConnections();
    void refreshVehicleList();
    void showMessage(const QString &title, const QString &message);
    void updateStatistics();
    void saveData();
    void loadData();
    
    // UI Creation
    QWidget* createAddVehicleTab();
    QWidget* createFleetOverviewTab();
    QWidget* createStatsTab();
    QWidget* createStatCard(const QString &title, QLabel **countLabel, const QString &color);

    // Persistence
    QString dataFilePath();

protected:
    void closeEvent(QCloseEvent *event) override;    
    // Styling
    QString getGlobalStylesheet();
    QString getButtonStylesheet(const QString &color1, const QString &color2);
    QString getTabStylesheet();
    QString getListWidgetStylesheet();

    // UI Components - Input
    QLineEdit *marqueInput;
    QLineEdit *modeleInput;
    QSpinBox *anneeInput;
    QSpinBox *portesInput;
    QSpinBox *cylindreeInput;
    QDoubleSpinBox *tonnageInput;
    QComboBox *vehicleTypeCombo;
    
    // UI Components - Buttons
    QPushButton *addVoitureBtn;
    QPushButton *addMotoBtn;
    QPushButton *addCamionBtn;
    QPushButton *displayBtn;
    QPushButton *clearBtn;
    QPushButton *removeBtn;
    
    // UI Components - Display
    QListWidget *vehicleListWidget = nullptr;
    QListWidget *voituresListWidget = nullptr;
    QListWidget *motosListWidget = nullptr;
    QListWidget *camionsListWidget = nullptr;
    QLabel *statusLabel = nullptr;
    QLabel *vehicleCountLabel = nullptr;
    QLabel *totalVehiclesLabel = nullptr;
    QLabel *voituresCountLabel = nullptr;
    QLabel *motosCountLabel = nullptr;
    QLabel *camionsCountLabel = nullptr;

    // Fleet table & filters
    QTableWidget *fleetTableWidget;
    QLineEdit *searchInput;
    QComboBox *filterCombo;

    // Data
    vector<Vehicule*> parkingEMSI;
};

#endif // MAINWINDOW_H
