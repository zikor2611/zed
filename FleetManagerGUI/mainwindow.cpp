#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QMessageBox>
#include <QMenuBar>
#include <QToolBar>
#include <QAction>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QStyleFactory>
#include <QApplication>
#include <QFont>
#include <QDateTime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), currentEditingRow(-1), isEditMode(false)
{
    setWindowTitle("Fleet Manager - Vehicle Management System");
    setWindowIcon(QIcon(":/icons/fleet_icon.png"));
    setGeometry(100, 100, 1200, 800);
    
    setupUI();
    createMenuBar();
    createToolBar();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    
    // Title Label
    QLabel *titleLabel = new QLabel("Fleet Manager - Vehicle Management System");
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(18);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);
    
    // Input Section
    QGroupBox *inputGroupBox = new QGroupBox("Vehicle Information");
    QVBoxLayout *inputLayout = new QVBoxLayout(inputGroupBox);
    
    // Row 1: Name and Model
    QHBoxLayout *row1 = new QHBoxLayout();
    row1->addWidget(new QLabel("Vehicle Name:"));
    nameInput = new QLineEdit();
    nameInput->setPlaceholderText("Enter vehicle name");
    row1->addWidget(nameInput);
    row1->addWidget(new QLabel("Model:"));
    modelInput = new QLineEdit();
    modelInput->setPlaceholderText("Enter model name");
    row1->addWidget(modelInput);
    inputLayout->addLayout(row1);
    
    // Row 2: License Plate and Year
    QHBoxLayout *row2 = new QHBoxLayout();
    row2->addWidget(new QLabel("License Plate:"));
    licensePlateInput = new QLineEdit();
    licensePlateInput->setPlaceholderText("Enter license plate");
    row2->addWidget(licensePlateInput);
    row2->addWidget(new QLabel("Year:"));
    yearInput = new QSpinBox();
    yearInput->setRange(1950, QDate::currentDate().year() + 1);
    yearInput->setValue(QDate::currentDate().year());
    row2->addWidget(yearInput);
    inputLayout->addLayout(row2);
    
    // Row 3: Status and Mileage
    QHBoxLayout *row3 = new QHBoxLayout();
    row3->addWidget(new QLabel("Status:"));
    statusComboBox = new QComboBox();
    statusComboBox->addItem("Active");
    statusComboBox->addItem("Inactive");
    statusComboBox->addItem("In Maintenance");
    statusComboBox->addItem("Retired");
    row3->addWidget(statusComboBox);
    row3->addWidget(new QLabel("Mileage (km):"));
    mileageInput = new QSpinBox();
    mileageInput->setRange(0, 999999);
    mileageInput->setValue(0);
    row3->addWidget(mileageInput);
    inputLayout->addLayout(row3);
    
    // Row 4: Driver
    QHBoxLayout *row4 = new QHBoxLayout();
    row4->addWidget(new QLabel("Driver:"));
    driverInput = new QLineEdit();
    driverInput->setPlaceholderText("Enter driver name");
    row4->addWidget(driverInput);
    inputLayout->addLayout(row4);
    
    mainLayout->addWidget(inputGroupBox);
    
    // Button Section
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    
    addButton = new QPushButton("Add Vehicle");
    addButton->setMinimumHeight(35);
    connect(addButton, &QPushButton::clicked, this, &MainWindow::onAddVehicle);
    buttonLayout->addWidget(addButton);
    
    editButton = new QPushButton("Edit Vehicle");
    editButton->setMinimumHeight(35);
    connect(editButton, &QPushButton::clicked, this, &MainWindow::onEditVehicle);
    buttonLayout->addWidget(editButton);
    
    updateButton = new QPushButton("Update Vehicle");
    updateButton->setMinimumHeight(35);
    updateButton->setEnabled(false);
    connect(updateButton, &QPushButton::clicked, this, &MainWindow::onUpdateVehicle);
    buttonLayout->addWidget(updateButton);
    
    deleteButton = new QPushButton("Delete Vehicle");
    deleteButton->setMinimumHeight(35);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::onDeleteVehicle);
    buttonLayout->addWidget(deleteButton);
    
    clearButton = new QPushButton("Clear Form");
    clearButton->setMinimumHeight(35);
    connect(clearButton, &QPushButton::clicked, this, &MainWindow::onClearForm);
    buttonLayout->addWidget(clearButton);
    
    mainLayout->addLayout(buttonLayout);
    
    // Search Section
    QHBoxLayout *searchLayout = new QHBoxLayout();
    searchLayout->addWidget(new QLabel("Search:"));
    QLineEdit *searchInput = new QLineEdit();
    searchInput->setPlaceholderText("Search by name or license plate");
    searchLayout->addWidget(searchInput);
    searchButton = new QPushButton("Search");
    searchButton->setMinimumHeight(30);
    searchLayout->addWidget(searchButton);
    mainLayout->addLayout(searchLayout);
    
    // Table Section
    QGroupBox *tableGroupBox = new QGroupBox("Vehicles List");
    QVBoxLayout *tableLayout = new QVBoxLayout(tableGroupBox);
    
    vehicleTable = new QTableWidget();
    vehicleTable->setColumnCount(8);
    vehicleTable->setHorizontalHeaderLabels({"Name", "Model", "License Plate", "Year", "Status", "Mileage (km)", "Driver", "Date Added"});
    vehicleTable->horizontalHeader()->setStretchLastSection(true);
    vehicleTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    vehicleTable->setSelectionMode(QAbstractItemView::SingleSelection);
    vehicleTable->setAlternatingRowColors(true);
    
    connect(vehicleTable, &QTableWidget::cellClicked, this, &MainWindow::onTableItemSelected);
    
    tableLayout->addWidget(vehicleTable);
    mainLayout->addWidget(tableGroupBox);
    
    // Export/Import Buttons
    QHBoxLayout *fileButtonLayout = new QHBoxLayout();
    fileButtonLayout->addStretch();
    
    exportButton = new QPushButton("Export to CSV");
    exportButton->setMinimumHeight(30);
    connect(exportButton, &QPushButton::clicked, this, &MainWindow::onExportData);
    fileButtonLayout->addWidget(exportButton);
    
    importButton = new QPushButton("Import from CSV");
    importButton->setMinimumHeight(30);
    connect(importButton, &QPushButton::clicked, this, &MainWindow::onImportData);
    fileButtonLayout->addWidget(importButton);
    
    mainLayout->addLayout(fileButtonLayout);
    
    // Status Bar
    statusLabel = new QLabel("Ready");
    statusBar()->addWidget(statusLabel);
    
    setCentralWidget(centralWidget);
}

void MainWindow::createMenuBar()
{
    QMenuBar *menuBar = new QMenuBar(this);
    setMenuBar(menuBar);
    
    // File Menu
    QMenu *fileMenu = menuBar->addMenu("&File");
    QAction *exportAction = fileMenu->addAction("&Export Data");
    connect(exportAction, &QAction::triggered, this, &MainWindow::onExportData);
    QAction *importAction = fileMenu->addAction("&Import Data");
    connect(importAction, &QAction::triggered, this, &MainWindow::onImportData);
    fileMenu->addSeparator();
    QAction *exitAction = fileMenu->addAction("E&xit");
    connect(exitAction, &QAction::triggered, this, &QWidget::close);
    
    // Edit Menu
    QMenu *editMenu = menuBar->addMenu("&Edit");
    QAction *addAction = editMenu->addAction("&Add Vehicle");
    connect(addAction, &QAction::triggered, this, &MainWindow::onAddVehicle);
    QAction *editAction = editMenu->addAction("&Edit Vehicle");
    connect(editAction, &QAction::triggered, this, &MainWindow::onEditVehicle);
    editMenu->addSeparator();
    QAction *deleteAction = editMenu->addAction("&Delete Vehicle");
    connect(deleteAction, &QAction::triggered, this, &MainWindow::onDeleteVehicle);
    
    // View Menu
    QMenu *viewMenu = menuBar->addMenu("&View");
    QAction *refreshAction = viewMenu->addAction("&Refresh");
    connect(refreshAction, &QAction::triggered, [this]() { loadVehiclesInTable(); });
    
    // Help Menu
    QMenu *helpMenu = menuBar->addMenu("&Help");
    QAction *aboutAction = helpMenu->addAction("&About");
    connect(aboutAction, &QAction::triggered, [this]() {
        QMessageBox::about(this, "About Fleet Manager",
            "Fleet Manager v1.0\n\n"
            "A comprehensive vehicle fleet management system.\n\n"
            "© 2025 Fleet Manager. All rights reserved.");
    });
}

void MainWindow::createToolBar()
{
    QToolBar *toolBar = addToolBar("Main Toolbar");
    toolBar->setMovable(false);
    
    toolBar->addAction("Add", this, &MainWindow::onAddVehicle);
    toolBar->addAction("Edit", this, &MainWindow::onEditVehicle);
    toolBar->addAction("Delete", this, &MainWindow::onDeleteVehicle);
    toolBar->addSeparator();
    toolBar->addAction("Export", this, &MainWindow::onExportData);
    toolBar->addAction("Import", this, &MainWindow::onImportData);
}

void MainWindow::onAddVehicle()
{
    if (nameInput->text().isEmpty() || modelInput->text().isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Please fill in all required fields (Name and Model).");
        return;
    }
    
    Vehicule vehicle(
        nameInput->text(),
        modelInput->text(),
        licensePlateInput->text(),
        yearInput->value(),
        statusComboBox->currentText(),
        mileageInput->value(),
        driverInput->text(),
        QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
    );
    
    vehicles.append(vehicle);
    loadVehiclesInTable();
    clearForm();
    statusLabel->setText(QString("Vehicle '%1' added successfully.").arg(nameInput->text()));
}

void MainWindow::onEditVehicle()
{
    int currentRow = vehicleTable->currentRow();
    if (currentRow == -1) {
        QMessageBox::warning(this, "Selection Error", "Please select a vehicle to edit.");
        return;
    }
    
    isEditMode = true;
    currentEditingRow = currentRow;
    enableEditMode(true);
    statusLabel->setText("Edit mode enabled. Click 'Update Vehicle' to save changes.");
}

void MainWindow::onUpdateVehicle()
{
    if (currentEditingRow == -1) return;
    
    if (nameInput->text().isEmpty() || modelInput->text().isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Please fill in all required fields.");
        return;
    }
    
    Vehicule vehicle(
        nameInput->text(),
        modelInput->text(),
        licensePlateInput->text(),
        yearInput->value(),
        statusComboBox->currentText(),
        mileageInput->value(),
        driverInput->text(),
        vehicles[currentEditingRow].getDateAdded()
    );
    
    vehicles[currentEditingRow] = vehicle;
    updateTableRow(currentEditingRow, vehicle);
    
    isEditMode = false;
    currentEditingRow = -1;
    enableEditMode(false);
    clearForm();
    statusLabel->setText("Vehicle updated successfully.");
}

void MainWindow::onDeleteVehicle()
{
    int currentRow = vehicleTable->currentRow();
    if (currentRow == -1) {
        QMessageBox::warning(this, "Selection Error", "Please select a vehicle to delete.");
        return;
    }
    
    QMessageBox::StandardButton reply = QMessageBox::question(this, "Confirm Delete",
        QString("Are you sure you want to delete '%1'?").arg(vehicles[currentRow].getName()),
        QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        vehicles.removeAt(currentRow);
        loadVehiclesInTable();
        clearForm();
        statusLabel->setText("Vehicle deleted successfully.");
    }
}

void MainWindow::onClearForm()
{
    clearForm();
    isEditMode = false;
    currentEditingRow = -1;
    enableEditMode(false);
    vehicleTable->clearSelection();
    statusLabel->setText("Form cleared.");
}

void MainWindow::onTableItemSelected(int row, int column)
{
    Q_UNUSED(column);
    
    if (row >= 0 && row < vehicles.size()) {
        const Vehicule &vehicle = vehicles[row];
        nameInput->setText(vehicle.getName());
        modelInput->setText(vehicle.getModel());
        licensePlateInput->setText(vehicle.getLicensePlate());
        yearInput->setValue(vehicle.getYear());
        statusComboBox->setCurrentText(vehicle.getStatus());
        mileageInput->setValue(vehicle.getMileage());
        driverInput->setText(vehicle.getDriver());
    }
}

void MainWindow::onSearchVehicle()
{
    QString searchTerm = qobject_cast<QLineEdit*>(sender())->text();
    // Implement search functionality
}

void MainWindow::onExportData()
{
    QString fileName = QFileDialog::getSaveFileName(this,
        "Export Vehicles", "", "CSV Files (*.csv);;All Files (*)");
    
    if (fileName.isEmpty()) return;
    
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Export Error", "Cannot open file for writing.");
        return;
    }
    
    QTextStream stream(&file);
    stream << "Name,Model,License Plate,Year,Status,Mileage,Driver,Date Added\n";
    
    for (const auto &vehicle : vehicles) {
        stream << vehicle.getName() << ","
               << vehicle.getModel() << ","
               << vehicle.getLicensePlate() << ","
               << vehicle.getYear() << ","
               << vehicle.getStatus() << ","
               << vehicle.getMileage() << ","
               << vehicle.getDriver() << ","
               << vehicle.getDateAdded() << "\n";
    }
    
    file.close();
    statusLabel->setText(QString("Data exported successfully to %1").arg(fileName));
    QMessageBox::information(this, "Export Successful", "Data has been exported to CSV file.");
}

void MainWindow::onImportData()
{
    QString fileName = QFileDialog::getOpenFileName(this,
        "Import Vehicles", "", "CSV Files (*.csv);;All Files (*)");
    
    if (fileName.isEmpty()) return;
    
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Import Error", "Cannot open file for reading.");
        return;
    }
    
    QTextStream stream(&file);
    QString headerLine = stream.readLine();
    
    while (!stream.atEnd()) {
        QString line = stream.readLine();
        QStringList fields = line.split(',');
        
        if (fields.size() >= 8) {
            Vehicule vehicle(
                fields[0],
                fields[1],
                fields[2],
                fields[3].toInt(),
                fields[4],
                fields[5].toInt(),
                fields[6],
                fields[7]
            );
            vehicles.append(vehicle);
        }
    }
    
    file.close();
    loadVehiclesInTable();
    statusLabel->setText(QString("Data imported successfully from %1").arg(fileName));
    QMessageBox::information(this, "Import Successful", "Data has been imported from CSV file.");
}

void MainWindow::loadVehiclesInTable()
{
    vehicleTable->setRowCount(0);
    
    for (int i = 0; i < vehicles.size(); ++i) {
        vehicleTable->insertRow(i);
        const Vehicule &vehicle = vehicles[i];
        
        vehicleTable->setItem(i, 0, new QTableWidgetItem(vehicle.getName()));
        vehicleTable->setItem(i, 1, new QTableWidgetItem(vehicle.getModel()));
        vehicleTable->setItem(i, 2, new QTableWidgetItem(vehicle.getLicensePlate()));
        vehicleTable->setItem(i, 3, new QTableWidgetItem(QString::number(vehicle.getYear())));
        vehicleTable->setItem(i, 4, new QTableWidgetItem(vehicle.getStatus()));
        vehicleTable->setItem(i, 5, new QTableWidgetItem(QString::number(vehicle.getMileage())));
        vehicleTable->setItem(i, 6, new QTableWidgetItem(vehicle.getDriver()));
        vehicleTable->setItem(i, 7, new QTableWidgetItem(vehicle.getDateAdded()));
    }
}

void MainWindow::clearForm()
{
    nameInput->clear();
    modelInput->clear();
    licensePlateInput->clear();
    yearInput->setValue(QDate::currentDate().year());
    statusComboBox->setCurrentIndex(0);
    mileageInput->setValue(0);
    driverInput->clear();
}

void MainWindow::enableEditMode(bool enable)
{
    addButton->setEnabled(!enable);
    editButton->setEnabled(!enable);
    deleteButton->setEnabled(!enable);
    updateButton->setEnabled(enable);
}

void MainWindow::updateTableRow(int row, const Vehicule &vehicle)
{
    vehicleTable->setItem(row, 0, new QTableWidgetItem(vehicle.getName()));
    vehicleTable->setItem(row, 1, new QTableWidgetItem(vehicle.getModel()));
    vehicleTable->setItem(row, 2, new QTableWidgetItem(vehicle.getLicensePlate()));
    vehicleTable->setItem(row, 3, new QTableWidgetItem(QString::number(vehicle.getYear())));
    vehicleTable->setItem(row, 4, new QTableWidgetItem(vehicle.getStatus()));
    vehicleTable->setItem(row, 5, new QTableWidgetItem(QString::number(vehicle.getMileage())));
    vehicleTable->setItem(row, 6, new QTableWidgetItem(vehicle.getDriver()));
    vehicleTable->setItem(row, 7, new QTableWidgetItem(vehicle.getDateAdded()));
}
