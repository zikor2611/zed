#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QSpinBox>
#include <QComboBox>
#include <QLabel>
#include <QList>
#include "vehicule.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onAddVehicle();
    void onEditVehicle();
    void onDeleteVehicle();
    void onUpdateVehicle();
    void onClearForm();
    void onTableItemSelected(int row, int column);
    void onSearchVehicle();
    void onExportData();
    void onImportData();

private:
    void setupUI();
    void createMenuBar();
    void createToolBar();
    void loadVehiclesInTable();
    void clearForm();
    void enableEditMode(bool enable);
    void updateTableRow(int row, const Vehicule &vehicle);
    
    // UI Components
    QTableWidget *vehicleTable;
    QLineEdit *nameInput;
    QLineEdit *modelInput;
    QLineEdit *licensePlateInput;
    QSpinBox *yearInput;
    QComboBox *statusComboBox;
    QSpinBox *mileageInput;
    QLineEdit *driverInput;
    QLabel *statusLabel;
    
    QPushButton *addButton;
    QPushButton *editButton;
    QPushButton *deleteButton;
    QPushButton *updateButton;
    QPushButton *clearButton;
    QPushButton *searchButton;
    QPushButton *exportButton;
    QPushButton *importButton;
    
    // Data
    QList<Vehicule> vehicles;
    int currentEditingRow;
    bool isEditMode;
};

#endif // MAINWINDOW_H
