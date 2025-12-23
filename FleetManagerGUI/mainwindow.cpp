#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QFont>
#include <QApplication>
#include <QScreen>
#include <QTabWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <QGridLayout>
#include <QFormLayout>
#include <QDialog>
#include <QFile>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QDir>
#include <QCloseEvent>
#include <QGraphicsDropShadowEffect> 

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {
    qDebug() << "MainWindow: constructor start";
    setWindowTitle("ðŸš— EMSI Fleet Manager Pro");
    setWindowIcon(QIcon(":/images/car.png"));
    setGeometry(100, 100, 1400, 800);
    setStyleSheet(getGlobalStylesheet());

    // Center the window on screen
    QScreen *screen = QApplication::primaryScreen();
    QRect screenGeometry = screen->geometry();
    int x = (screenGeometry.width() - this->width()) / 2;
    int y = (screenGeometry.height() - this->height()) / 2;
    move(x, y);

    setupUI();
    setupConnections();

    // Load persisted data (if any)
    loadData();

    statusLabel->setText("âœ… SystÃ¨me prÃªt - Garage EMSI chargÃ©");
    qDebug() << "MainWindow: constructor end";
}

MainWindow::~MainWindow() {
    qDebug() << "MainWindow: destructor";
    for (size_t i = 0; i < parkingEMSI.size(); ++i) {
        delete parkingEMSI[i];
    }
    parkingEMSI.clear();
}

void MainWindow::setupUI() {
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    // ===== HEADER BAR =====
    QWidget *headerWidget = new QWidget();
    headerWidget->setFixedHeight(80);
    headerWidget->setStyleSheet(
        "background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);"
        "border-bottom: 3px solid #5568d3;"
    );
    QHBoxLayout *headerLayout = new QHBoxLayout(headerWidget);
    headerLayout->setContentsMargins(20, 15, 20, 15);
    headerLayout->setSpacing(15);

    QLabel *appTitle = new QLabel("ðŸš— EMSI Fleet Manager Pro");
    QFont titleFont;
    titleFont.setPointSize(20);
    titleFont.setBold(true);
    appTitle->setFont(titleFont);
    appTitle->setStyleSheet("color: white; font-weight: bold;");
    headerLayout->addWidget(appTitle);

    headerLayout->addStretch();

    QLabel *versionLabel = new QLabel("v2.0");
    versionLabel->setStyleSheet("color: rgba(255,255,255,0.7); font-size: 12px;");
    headerLayout->addWidget(versionLabel);

    mainLayout->addWidget(headerWidget);

    // ===== CONTENT WITH TABS =====
    QTabWidget *tabWidget = new QTabWidget();
    tabWidget->setStyleSheet(getTabStylesheet());
    tabWidget->setDocumentMode(false);

    // Tab 1: Add Vehicles
    QWidget *addVehicleTab = createAddVehicleTab();
    tabWidget->addTab(addVehicleTab, "âž• Ajouter VÃ©hicule");

    // Tab 2: Fleet Overview
    QWidget *fleetTab = createFleetOverviewTab();
    tabWidget->addTab(fleetTab, "ðŸ“Š Garage");

    // Tab 3: Statistics
    QWidget *statsTab = createStatsTab();
    tabWidget->addTab(statsTab, "ðŸ“ˆ Statistiques");

    mainLayout->addWidget(tabWidget);

    // ===== FOOTER STATUS BAR =====
    QWidget *footerWidget = new QWidget();
    footerWidget->setFixedHeight(50);
    footerWidget->setStyleSheet("background-color: #f8f9fa; border-top: 1px solid #e8eaed;");
    QHBoxLayout *footerLayout = new QHBoxLayout(footerWidget);
    footerLayout->setContentsMargins(20, 10, 20, 10);
    footerLayout->setSpacing(15);

    statusLabel = new QLabel("âœ… SystÃ¨me prÃªt - Garage EMSI vide");
    statusLabel->setStyleSheet(
        "color: #2e7d32; "
        "font-weight: 500; "
        "font-size: 11px;"
    );
    footerLayout->addWidget(statusLabel);

    vehicleCountLabel = new QLabel("Total: 0 vÃ©hicules");
    vehicleCountLabel->setStyleSheet(
        "color: #1976d2; "
        "font-weight: 500; "
        "font-size: 11px;"
    );
    vehicleCountLabel->setAlignment(Qt::AlignRight);
    footerLayout->addWidget(vehicleCountLabel);

    mainLayout->addWidget(footerWidget);

    setCentralWidget(centralWidget);
}

void MainWindow::setupConnections() {
    connect(addVoitureBtn, &QPushButton::clicked, this, &MainWindow::onAddVoiture);
    connect(addMotoBtn, &QPushButton::clicked, this, &MainWindow::onAddMoto);
    connect(addCamionBtn, &QPushButton::clicked, this, &MainWindow::onAddCamion);
    connect(displayBtn, &QPushButton::clicked, this, &MainWindow::onDisplayGarage);
    connect(clearBtn, &QPushButton::clicked, this, &MainWindow::onClearInputs);
    connect(removeBtn, &QPushButton::clicked, this, &MainWindow::onRemoveVehicle);

    if (searchInput) connect(searchInput, &QLineEdit::textChanged, this, &MainWindow::onSearchTextChanged);
    if (filterCombo) connect(filterCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onFilterChanged);
    if (fleetTableWidget) connect(fleetTableWidget, &QTableWidget::cellDoubleClicked, this, &MainWindow::onTableDoubleClicked);
}

void MainWindow::onAddVoiture() {
    QString marque = marqueInput->text().trimmed();
    QString modele = modeleInput->text().trimmed();
    int annee = anneeInput->value();
    int portes = portesInput->value();

    if (marque.isEmpty() || modele.isEmpty()) {
        showMessage("Erreur", "Veuillez entrer la marque et le modÃ¨le");
        return;
    }

    parkingEMSI.push_back(new Voiture(marque.toStdString(), modele.toStdString(), annee, portes));
    statusLabel->setText(QString::number(parkingEMSI.size()) + " vÃ©hicule(s) dans le garage");
    vehicleCountLabel->setText("Total: " + QString::number(parkingEMSI.size()) + " vÃ©hicules");
    updateStatistics();
    refreshVehicleList();
    saveData();
    onClearInputs();
}

void MainWindow::onAddMoto() {
    QString marque = marqueInput->text().trimmed();
    QString modele = modeleInput->text().trimmed();
    int annee = anneeInput->value();
    int cylindree = cylindreeInput->value();

    if (marque.isEmpty() || modele.isEmpty()) {
        showMessage("Erreur", "Veuillez entrer la marque et le modÃ¨le");
        return;
    }

    parkingEMSI.push_back(new Moto(marque.toStdString(), modele.toStdString(), annee, cylindree));
    statusLabel->setText(QString::number(parkingEMSI.size()) + " vÃ©hicule(s) dans le garage");
    vehicleCountLabel->setText("Total: " + QString::number(parkingEMSI.size()) + " vÃ©hicules");
    updateStatistics();
    refreshVehicleList();
    saveData();
    onClearInputs();
}

void MainWindow::onAddCamion() {
    QString marque = marqueInput->text().trimmed();
    QString modele = modeleInput->text().trimmed();
    int annee = anneeInput->value();
    double tonnage = tonnageInput->value();

    if (marque.isEmpty() || modele.isEmpty()) {
        showMessage("Erreur", "Veuillez entrer la marque et le modÃ¨le");
        return;
    }

    parkingEMSI.push_back(new Camion(marque.toStdString(), modele.toStdString(), annee, tonnage));
    statusLabel->setText(QString::number(parkingEMSI.size()) + " vÃ©hicule(s) dans le garage");
    vehicleCountLabel->setText("Total: " + QString::number(parkingEMSI.size()) + " vÃ©hicules");
    updateStatistics();
    refreshVehicleList();
    saveData();
    onClearInputs();
}

void MainWindow::onDisplayGarage() {
    refreshVehicleList();
    showMessage("Info", "Liste rafraÃ®chie - " + QString::number(parkingEMSI.size()) + " vÃ©hicule(s)");
}

void MainWindow::onClearInputs() {
    marqueInput->clear();
    modeleInput->clear();
    anneeInput->setValue(2024);
    portesInput->setValue(4);
    cylindreeInput->setValue(500);
    tonnageInput->setValue(10.0);
    marqueInput->setFocus();
}

void MainWindow::onRemoveVehicle() {
    // Check which list has a selection
    int currentRow = -1;
    QListWidget *selectedList = nullptr;
    bool fromTable = false;

    if (fleetTableWidget && fleetTableWidget->currentRow() >= 0) {
        currentRow = fleetTableWidget->currentRow();
        fromTable = true;
    } else if (voituresListWidget && voituresListWidget->currentRow() >= 0) {
        currentRow = voituresListWidget->currentRow();
        selectedList = voituresListWidget;
    } else if (motosListWidget && motosListWidget->currentRow() >= 0) {
        currentRow = motosListWidget->currentRow();
        selectedList = motosListWidget;
    } else if (camionsListWidget && camionsListWidget->currentRow() >= 0) {
        currentRow = camionsListWidget->currentRow();
        selectedList = camionsListWidget;
    }

    if (currentRow < 0) {
        showMessage("Erreur", "SÃ©lectionnez un vÃ©hicule Ã  supprimer");
        return;
    }

    // Confirm deletion
    QMessageBox::StandardButton reply = QMessageBox::question(this, "Confirmer", "Supprimer le vÃ©hicule sÃ©lectionnÃ© ?", QMessageBox::Yes | QMessageBox::No);
    if (reply != QMessageBox::Yes) return;

    // Find and remove the vehicle from the main list by exact display text match
    QString selectedText;
    if (fromTable && fleetTableWidget && fleetTableWidget->item(currentRow, 4)) {
        selectedText = fleetTableWidget->item(currentRow, 4)->text();
    } else if (selectedList) {
        selectedText = selectedList->item(currentRow)->text();
    }

    for (size_t i = 0; i < parkingEMSI.size(); ++i) {
        QString displayText = QString::fromStdString(parkingEMSI[i]->getDisplayText());
        if (!selectedText.isEmpty() && displayText == selectedText) {
            delete parkingEMSI[i];
            parkingEMSI.erase(parkingEMSI.begin() + i);
            break;
        }
    }

    statusLabel->setText(QString::number(parkingEMSI.size()) + " vÃ©hicule(s) dans le garage");
    vehicleCountLabel->setText("Total: " + QString::number(parkingEMSI.size()) + " vÃ©hicules");
    updateStatistics();
    refreshVehicleList();
    saveData();
}

QWidget* MainWindow::createAddVehicleTab() {
    QWidget *tabWidget = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tabWidget);
    layout->setSpacing(15);
    layout->setContentsMargins(20, 20, 20, 20);

    // ===== VEHICLE INFO CARD =====
    QGroupBox *vehicleInfoGroup = new QGroupBox("ðŸ“‹ Informations VÃ©hicule");
    QGridLayout *gridLayout = new QGridLayout(vehicleInfoGroup);
    gridLayout->setSpacing(12);

    // Marque
    QLabel *marqueLabel = new QLabel("ðŸ·ï¸ Marque:");
    marqueLabel->setStyleSheet("font-weight: 600; color: #202124;");
    gridLayout->addWidget(marqueLabel, 0, 0);
    marqueInput = new QLineEdit();
    marqueInput->setPlaceholderText("Ex: BMW, Honda, Volvo...");
    gridLayout->addWidget(marqueInput, 0, 1);

    // Modele
    QLabel *modeleLabel = new QLabel("ðŸš— ModÃ¨le:");
    modeleLabel->setStyleSheet("font-weight: 600; color: #202124;");
    gridLayout->addWidget(modeleLabel, 0, 2);
    modeleInput = new QLineEdit();
    modeleInput->setPlaceholderText("Ex: 3 Series, CB500...");
    gridLayout->addWidget(modeleInput, 0, 3);

    // Annee
    QLabel *anneeLabel = new QLabel("ðŸ“… AnnÃ©e:");
    anneeLabel->setStyleSheet("font-weight: 600; color: #202124;");
    gridLayout->addWidget(anneeLabel, 1, 0);
    anneeInput = new QSpinBox();
    anneeInput->setMinimum(1900);
    anneeInput->setMaximum(2100);
    anneeInput->setValue(2024);
    anneeInput->setMinimumWidth(100);
    gridLayout->addWidget(anneeInput, 1, 1);

    layout->addWidget(vehicleInfoGroup);

    // ===== SPECIFICATIONS CARD =====
    QGroupBox *specsGroup = new QGroupBox("âš™ï¸ SpÃ©cifications");
    QGridLayout *specsLayout = new QGridLayout(specsGroup);
    specsLayout->setSpacing(12);

    // Portes
    QLabel *portesLabel = new QLabel("ðŸšª Portes:");
    portesLabel->setStyleSheet("font-weight: 600; color: #202124;");
    specsLayout->addWidget(portesLabel, 0, 0);
    portesInput = new QSpinBox();
    portesInput->setMinimum(2);
    portesInput->setMaximum(5);
    portesInput->setValue(4);
    specsLayout->addWidget(portesInput, 0, 1);

    // Cylindree
    QLabel *cylindreeLabel = new QLabel("âš¡ CylindrÃ©e (cc):");
    cylindreeLabel->setStyleSheet("font-weight: 600; color: #202124;");
    specsLayout->addWidget(cylindreeLabel, 0, 2);
    cylindreeInput = new QSpinBox();
    cylindreeInput->setMinimum(50);
    cylindreeInput->setMaximum(2000);
    cylindreeInput->setValue(500);
    specsLayout->addWidget(cylindreeInput, 0, 3);

    // Tonnage
    QLabel *tonnageLabel = new QLabel("âš–ï¸ Tonnage (T):");
    tonnageLabel->setStyleSheet("font-weight: 600; color: #202124;");
    specsLayout->addWidget(tonnageLabel, 1, 0);
    tonnageInput = new QDoubleSpinBox();
    tonnageInput->setMinimum(0.0);
    tonnageInput->setMaximum(1000.0);
    tonnageInput->setValue(10.0);
    tonnageInput->setDecimals(2);
    specsLayout->addWidget(tonnageInput, 1, 1);

    layout->addWidget(specsGroup);

    layout->addSpacing(15);

    // ===== ACTION BUTTONS =====
    QGroupBox *buttonsGroup = new QGroupBox("ðŸŽ¯ Actions");
    QVBoxLayout *buttonLayout = new QVBoxLayout(buttonsGroup);
    buttonLayout->setSpacing(10);

    addVoitureBtn = new QPushButton("ðŸš™ Ajouter Voiture");
    addVoitureBtn->setMinimumHeight(64);
    addVoitureBtn->setStyleSheet(getButtonStylesheet("#2196F3", "#1976D2"));
    buttonLayout->addWidget(addVoitureBtn);
    QGraphicsDropShadowEffect *shadowAddV = new QGraphicsDropShadowEffect(addVoitureBtn);
    shadowAddV->setBlurRadius(18);
    shadowAddV->setOffset(0, 6);
    shadowAddV->setColor(QColor(0,0,0,80));
    addVoitureBtn->setGraphicsEffect(shadowAddV);

    addMotoBtn = new QPushButton("ðŸï¸ Ajouter Moto");
    addMotoBtn->setMinimumHeight(64);
    addMotoBtn->setStyleSheet(getButtonStylesheet("#FF6B6B", "#E63946"));
    buttonLayout->addWidget(addMotoBtn);
    QGraphicsDropShadowEffect *shadowAddM = new QGraphicsDropShadowEffect(addMotoBtn);
    shadowAddM->setBlurRadius(18);
    shadowAddM->setOffset(0, 6);
    shadowAddM->setColor(QColor(0,0,0,80));
    addMotoBtn->setGraphicsEffect(shadowAddM);

    addCamionBtn = new QPushButton("ðŸšš Ajouter Camion");
    addCamionBtn->setMinimumHeight(64);
    addCamionBtn->setStyleSheet(getButtonStylesheet("#FFA726", "#F57C00"));
    buttonLayout->addWidget(addCamionBtn);
    QGraphicsDropShadowEffect *shadowAddC = new QGraphicsDropShadowEffect(addCamionBtn);
    shadowAddC->setBlurRadius(18);
    shadowAddC->setOffset(0, 6);
    shadowAddC->setColor(QColor(0,0,0,80));
    addCamionBtn->setGraphicsEffect(shadowAddC);

    clearBtn = new QPushButton("ðŸ”„ Effacer les champs");
    clearBtn->setMinimumHeight(54);
    clearBtn->setStyleSheet(getButtonStylesheet("#7b8f9d", "#546e7a"));
    buttonLayout->addWidget(clearBtn);
    QGraphicsDropShadowEffect *shadowClear = new QGraphicsDropShadowEffect(clearBtn);
    shadowClear->setBlurRadius(14);
    shadowClear->setOffset(0, 4);
    shadowClear->setColor(QColor(0,0,0,60));
    clearBtn->setGraphicsEffect(shadowClear);

    layout->addWidget(buttonsGroup);
    layout->addStretch();

    return tabWidget;
}

QWidget* MainWindow::createFleetOverviewTab() {
    QWidget *tabWidget = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tabWidget);
    layout->setSpacing(15);
    layout->setContentsMargins(20, 20, 20, 20);

    // ===== SEARCH / FILTER BAR =====
    QWidget *filterBar = new QWidget();
    QHBoxLayout *filterLayout = new QHBoxLayout(filterBar);
    filterLayout->setContentsMargins(0, 0, 0, 0);
    filterLayout->setSpacing(10);

    QLabel *searchLabel = new QLabel("ðŸ”Ž Rechercher:");
    filterLayout->addWidget(searchLabel);

    searchInput = new QLineEdit();
    searchInput->setPlaceholderText("Rechercher par marque, modÃ¨le, ou annÃ©e...");
    searchInput->setMinimumWidth(300);
    filterLayout->addWidget(searchInput);

    filterLayout->addStretch();

    QLabel *filterLabel = new QLabel("Filtrer:");
    filterLayout->addWidget(filterLabel);

    filterCombo = new QComboBox();
    filterCombo->addItem("Tous");
    filterCombo->addItem("Voiture");
    filterCombo->addItem("Moto");
    filterCombo->addItem("Camion");
    filterLayout->addWidget(filterCombo);

    layout->addWidget(filterBar);

    // ===== FLEET TABLE =====
    fleetTableWidget = new QTableWidget();
    fleetTableWidget->setColumnCount(5);
    QStringList headers;
    headers << "Type" << "Marque" << "ModÃ¨le" << "AnnÃ©e" << "DÃ©tails";
    fleetTableWidget->setHorizontalHeaderLabels(headers);
    fleetTableWidget->horizontalHeader()->setStretchLastSection(true);
    fleetTableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    fleetTableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    fleetTableWidget->setAlternatingRowColors(true);
    fleetTableWidget->setStyleSheet(getListWidgetStylesheet());
    fleetTableWidget->setMinimumHeight(300);

    layout->addWidget(fleetTableWidget);

    // ===== ACTION BUTTONS =====
    QHBoxLayout *actionLayout = new QHBoxLayout();
    actionLayout->setSpacing(10);

    displayBtn = new QPushButton("ðŸ”„ RafraÃ®chir Liste");
    displayBtn->setMinimumHeight(56);
    displayBtn->setStyleSheet(getButtonStylesheet("#388e3c", "#2e7d32"));
    actionLayout->addWidget(displayBtn);
    QGraphicsDropShadowEffect *shadowDisplay = new QGraphicsDropShadowEffect(displayBtn);
    shadowDisplay->setBlurRadius(14);
    shadowDisplay->setOffset(0, 4);
    shadowDisplay->setColor(QColor(0,0,0,60));
    displayBtn->setGraphicsEffect(shadowDisplay);

    removeBtn = new QPushButton("ðŸ—‘ï¸ Supprimer SÃ©lectionnÃ©");
    removeBtn->setMinimumHeight(56);
    removeBtn->setStyleSheet(getButtonStylesheet("#d32f2f", "#c62828"));
    actionLayout->addWidget(removeBtn);
    QGraphicsDropShadowEffect *shadowRemove = new QGraphicsDropShadowEffect(removeBtn);
    shadowRemove->setBlurRadius(14);
    shadowRemove->setOffset(0, 4);
    shadowRemove->setColor(QColor(0,0,0,60));
    removeBtn->setGraphicsEffect(shadowRemove);

    QPushButton *editBtn = new QPushButton("âœï¸ Modifier");
    editBtn->setMinimumHeight(56);
    editBtn->setStyleSheet(getButtonStylesheet("#4caf50", "#388e3c"));
    actionLayout->addWidget(editBtn);
    QGraphicsDropShadowEffect *shadowEdit = new QGraphicsDropShadowEffect(editBtn);
    shadowEdit->setBlurRadius(14);
    shadowEdit->setOffset(0, 4);
    shadowEdit->setColor(QColor(0,0,0,60));
    editBtn->setGraphicsEffect(shadowEdit);

    layout->addLayout(actionLayout);

    // Connect edit button
    connect(editBtn, &QPushButton::clicked, this, &MainWindow::onEditSelected);

    // Keep the old vehicleListWidget hidden but available for compatibility
    vehicleListWidget = new QListWidget();
    vehicleListWidget->hide();

    return tabWidget;
}

QWidget* MainWindow::createStatsTab() {
    QWidget *tabWidget = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(tabWidget);
    layout->setSpacing(20);
    layout->setContentsMargins(20, 20, 20, 20);

    // ===== MAIN STATS CARD =====
    QGroupBox *mainStatsGroup = new QGroupBox("ðŸ“Š RÃ©sumÃ© Garage");
    mainStatsGroup->setStyleSheet(
        "QGroupBox {"
        "  border: 3px solid #667eea;"
        "  border-radius: 12px;"
        "  padding: 20px;"
        "  font-weight: 700;"
        "  color: #1a1a1a;"
        "  font-size: 14px;"
        "}"
    );
    QGridLayout *mainLayout = new QGridLayout(mainStatsGroup);
    mainLayout->setSpacing(20);

    // Total Vehicles Card
    QLabel *totalLabel = new QLabel("ðŸ“ˆ Total VÃ©hicules");
    totalLabel->setStyleSheet("font-weight: 700; font-size: 13px; color: #667eea;");
    mainLayout->addWidget(totalLabel, 0, 0);
    totalVehiclesLabel = new QLabel("0");
    totalVehiclesLabel->setStyleSheet("font-size: 36px; font-weight: bold; color: #667eea;");
    totalVehiclesLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(totalVehiclesLabel, 1, 0);

    layout->addWidget(mainStatsGroup);

    // ===== VEHICLES BY TYPE =====
    QGroupBox *typeStatsGroup = new QGroupBox("ðŸš— VÃ©hicules par Type");
    typeStatsGroup->setStyleSheet(
        "QGroupBox {"
        "  border: 2px solid #e8eaed;"
        "  border-radius: 12px;"
        "  padding: 20px;"
        "  font-weight: 700;"
        "  color: #1a1a1a;"
        "  font-size: 13px;"
        "}"
    );
    QVBoxLayout *typeLayout = new QVBoxLayout(typeStatsGroup);
    typeLayout->setSpacing(15);

    // Voitures Card
    QWidget *voitureCard = createStatCard("ðŸš™ Voitures", &voituresCountLabel, "#2196F3");
    typeLayout->addWidget(voitureCard);

    // Motos Card
    QWidget *motoCard = createStatCard("ðŸï¸ Motos", &motosCountLabel, "#FF6B6B");
    typeLayout->addWidget(motoCard);

    // Camions Card
    QWidget *camionCard = createStatCard("ðŸšš Camions", &camionsCountLabel, "#FFA726");
    typeLayout->addWidget(camionCard);

    layout->addWidget(typeStatsGroup);
    layout->addStretch();

    return tabWidget;
}

QWidget* MainWindow::createStatCard(const QString &title, QLabel **countLabel, const QString &color) {
    QWidget *card = new QWidget();
    card->setStyleSheet(
        "QWidget {"
        "  background: linear-gradient(to right, " + color + "15, " + color + "08);"
        "  border: 2px solid " + color + "40;"
        "  border-radius: 8px;"
        "  padding: 15px;"
        "}"
    );
    
    QHBoxLayout *cardLayout = new QHBoxLayout(card);
    cardLayout->setSpacing(20);
    cardLayout->setContentsMargins(15, 10, 15, 10);

    QLabel *titleLabel = new QLabel(title);
    titleLabel->setStyleSheet("font-weight: 700; font-size: 13px; color: #1a1a1a;");
    cardLayout->addWidget(titleLabel);

    cardLayout->addStretch();

    *countLabel = new QLabel("0");
    (*countLabel)->setStyleSheet("font-size: 28px; font-weight: bold; color: " + color + ";");
    (*countLabel)->setAlignment(Qt::AlignCenter);
    (*countLabel)->setMinimumWidth(60);
    cardLayout->addWidget(*countLabel);

    return card;
}

QString MainWindow::getGlobalStylesheet() {
    return
        "QMainWindow { background-color: #ffffff; }"
        "QWidget { color: #1a1a1a; }"
        "QGroupBox {"
        "  border: 2px solid #d0d0d0;"
        "  border-radius: 12px;"
        "  padding: 15px;"
        "  font-weight: 700;"
        "  color: #1a1a1a;"
        "  font-size: 13px;"
        "  margin-top: 10px;"
        "}"
        "QGroupBox::title {"
        "  subcontrol-origin: margin;"
        "  left: 15px;"
        "  padding: 0px 5px 0px 5px;"
        "  font-weight: 700;"
        "  font-size: 13px;"
        "}"
        "QLineEdit {"
        "  border: 2px solid #b0b0b0;"
        "  border-radius: 6px;"
        "  padding: 12px;"
        "  background-color: #ffffff;"
        "  color: #000000;"
        "  font-size: 12px;"
        "  font-weight: 500;"
        "}"
        "QLineEdit:focus {"
        "  border: 3px solid #667eea;"
        "  background-color: #f8f9fa;"
        "  color: #000000;"
        "}"
        "QSpinBox, QDoubleSpinBox {"
        "  border: 2px solid #b0b0b0;"
        "  border-radius: 6px;"
        "  padding: 10px;"
        "  background-color: #ffffff;"
        "  color: #000000;"
        "  font-size: 12px;"
        "  font-weight: 500;"
        "}"
        "QSpinBox:focus, QDoubleSpinBox:focus {"
        "  border: 3px solid #667eea;"
        "  background-color: #f8f9fa;"
        "  color: #000000;"
        "}"
        "QLabel {"
        "  color: #1a1a1a;"
        "  font-weight: 600;"
        "  font-size: 12px;"
        "}";
}

QString MainWindow::getButtonStylesheet(const QString &color1, const QString &color2) {
    return
        "QPushButton {"
        "  background: linear-gradient(135deg, " + color1 + " 0%, " + color2 + " 100%);"
        "  color: white;"
        "  padding: 14px 20px;"
        "  min-height: 48px;"
        "  border: none;"
        "  border-radius: 10px;"
        "  font-weight: 700;"
        "  font-size: 14px;"
        "  letter-spacing: 0.6px;"
        "}"
        "QPushButton:hover {"
        "  background: linear-gradient(135deg, " + color2 + " 0%, " + color2 + " 100%);"
        "}"
        "QPushButton:pressed {"
        "  opacity: 0.95;"
        "}"; 
}

QString MainWindow::getTabStylesheet() {
    return
        "QTabWidget::pane {"
        "  border: 1px solid #e8eaed;"
        "  padding: 0px;"
        "}"
        "QTabBar::tab {"
        "  background-color: #f8f9fa;"
        "  color: #202124;"
        "  padding: 12px 20px;"
        "  margin-right: 2px;"
        "  border: none;"
        "  font-weight: 500;"
        "  font-size: 12px;"
        "}"
        "QTabBar::tab:selected {"
        "  background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);"
        "  color: white;"
        "  border-bottom: 3px solid #667eea;"
        "}"
        "QTabBar::tab:hover:!selected {"
        "  background-color: #e8eaed;"
        "}"
        "QWidget {"
        "  color: #202124;"
        "}";
}

QString MainWindow::getListWidgetStylesheet() {
    return
        "QListWidget {"
        "  border: 2px solid #d0d0d0;"
        "  border-radius: 8px;"
        "  background-color: #ffffff;"
        "  padding: 8px;"
        "  font-size: 12px;"
        "}"
        "QListWidget::item {"
        "  padding: 12px;"
        "  border-radius: 4px;"
        "  margin: 4px 0px;"
        "  background: linear-gradient(to right, #f8f9fa, #ffffff);"
        "  color: #1a1a1a;"
        "  font-weight: 500;"
        "}"
        "QListWidget::item:selected {"
        "  background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);"
        "  color: white;"
        "}"
        "QListWidget::item:hover:!selected {"
        "  background: linear-gradient(to right, #e3f2fd, #f0f4f8);"
        "}";
}void MainWindow::refreshVehicleList() {
    if (vehicleListWidget) vehicleListWidget->clear();
    if (voituresListWidget) voituresListWidget->clear();
    if (motosListWidget) motosListWidget->clear();
    if (camionsListWidget) camionsListWidget->clear();
    if (fleetTableWidget) fleetTableWidget->setRowCount(0);

    for (size_t i = 0; i < parkingEMSI.size(); ++i) {
        QString displayText = QString::fromStdString(parkingEMSI[i]->getDisplayText());
        QString type = QString::fromStdString(parkingEMSI[i]->getType()).toUpper();
        QString displayType = (type == "VOITURE") ? "Voiture" : (type == "MOTO") ? "Moto" : (type == "CAMION") ? "Camion" : type;

        // Add to appropriate list based on type
        if (type == "VOITURE") {
            if (voituresListWidget) voituresListWidget->addItem(displayText);
        } else if (type == "MOTO") {
            if (motosListWidget) motosListWidget->addItem(displayText);
        } else if (type == "CAMION") {
            if (camionsListWidget) camionsListWidget->addItem(displayText);
        }

        // Also add to main list for compatibility
        if (vehicleListWidget) vehicleListWidget->addItem(displayText);

        // Add to main fleet table
        if (fleetTableWidget) {
            int row = fleetTableWidget->rowCount();
            fleetTableWidget->insertRow(row);
            fleetTableWidget->setItem(row, 0, new QTableWidgetItem(displayType));
            fleetTableWidget->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(parkingEMSI[i]->getMarque())));
            fleetTableWidget->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(parkingEMSI[i]->getModele())));
            fleetTableWidget->setItem(row, 3, new QTableWidgetItem(QString::number(parkingEMSI[i]->getAnnee())));
            fleetTableWidget->setItem(row, 4, new QTableWidgetItem(displayText));
        }
    }

    // Re-apply any active filters/search
    if (searchInput || filterCombo) {
        onSearchTextChanged(searchInput ? searchInput->text() : "");
    }
}

void MainWindow::onSearchTextChanged(const QString &text) {
    QString filter = text.trimmed().toLower();
    QString typeFilter = "Tous";
    if (filterCombo) typeFilter = filterCombo->currentText();

    if (!fleetTableWidget) return;

    for (int r = 0; r < fleetTableWidget->rowCount(); ++r) {
        bool matchesSearch = filter.isEmpty();
        if (!filter.isEmpty()) {
            for (int c = 0; c < fleetTableWidget->columnCount(); ++c) {
                QTableWidgetItem *it = fleetTableWidget->item(r, c);
                if (!it) continue;
                if (it->text().toLower().contains(filter)) {
                    matchesSearch = true;
                    break;
                }
            }
        }

        bool matchesType = (typeFilter == "Tous") || (fleetTableWidget->item(r, 0)->text().toLower().contains(typeFilter.toLower()));
        fleetTableWidget->setRowHidden(r, !(matchesSearch && matchesType));
    }
}

void MainWindow::onFilterChanged(int index) {
    Q_UNUSED(index);
    onSearchTextChanged(searchInput ? searchInput->text() : "");
}

void MainWindow::onTableDoubleClicked(int row, int column) {
    Q_UNUSED(column);
    if (!fleetTableWidget) return;
    if (row < 0 || row >= static_cast<int>(parkingEMSI.size())) return;

    // Reuse the edit flow
    // Find the vehicle index corresponding to the selected visible row
    onEditSelected();
}

void MainWindow::onEditSelected() {
    if (!fleetTableWidget) return;
    int row = fleetTableWidget->currentRow();
    if (row < 0 || row >= static_cast<int>(parkingEMSI.size())) return;

    Vehicule *v = parkingEMSI[row];
    QString type = QString::fromStdString(v->getType());

    // Build edit dialog
    QDialog dlg(this);
    dlg.setWindowTitle("Modifier VÃ©hicule");
    QFormLayout *form = new QFormLayout(&dlg);

    QLineEdit *marqueE = new QLineEdit(QString::fromStdString(v->getMarque()));
    form->addRow("Marque:", marqueE);

    QLineEdit *modeleE = new QLineEdit(QString::fromStdString(v->getModele()));
    form->addRow("ModÃ¨le:", modeleE);

    QSpinBox *anneeE = new QSpinBox();
    anneeE->setMinimum(1900);
    anneeE->setMaximum(2100);
    anneeE->setValue(v->getAnnee());
    form->addRow("AnnÃ©e:", anneeE);

    QSpinBox *portesE = nullptr;
    QSpinBox *cylE = nullptr;
    QDoubleSpinBox *tonE = nullptr;

    if (type == "VOITURE") {
        portesE = new QSpinBox();
        portesE->setMinimum(2);
        portesE->setMaximum(6);
        portesE->setValue(dynamic_cast<Voiture*>(v)->getNombrePortes());
        form->addRow("Portes:", portesE);
    } else if (type == "MOTO") {
        cylE = new QSpinBox();
        cylE->setMinimum(50);
        cylE->setMaximum(2000);
        cylE->setValue(dynamic_cast<Moto*>(v)->getCylindree());
        form->addRow("CylindrÃ©e (cc):", cylE);
    } else if (type == "CAMION") {
        tonE = new QDoubleSpinBox();
        tonE->setMinimum(0.0);
        tonE->setMaximum(1000.0);
        tonE->setDecimals(2);
        tonE->setValue(dynamic_cast<Camion*>(v)->getTonnage());
        form->addRow("Tonnage (T):", tonE);
    }

    QHBoxLayout *buttons = new QHBoxLayout();
    buttons->addStretch();
    QPushButton *saveBtn = new QPushButton("Enregistrer");
    saveBtn->setMinimumHeight(50);
    saveBtn->setStyleSheet(getButtonStylesheet("#4caf50", "#388e3c"));
    QGraphicsDropShadowEffect *shadowSave = new QGraphicsDropShadowEffect(saveBtn);
    shadowSave->setBlurRadius(12);
    shadowSave->setOffset(0,4);
    shadowSave->setColor(QColor(0,0,0,60));
    saveBtn->setGraphicsEffect(shadowSave);
    QPushButton *cancelBtn = new QPushButton("Annuler");
    cancelBtn->setMinimumHeight(50);
    cancelBtn->setStyleSheet(getButtonStylesheet("#7b8f9d", "#546e7a"));
    QGraphicsDropShadowEffect *shadowCancel = new QGraphicsDropShadowEffect(cancelBtn);
    shadowCancel->setBlurRadius(12);
    shadowCancel->setOffset(0,4);
    shadowCancel->setColor(QColor(0,0,0,60));
    cancelBtn->setGraphicsEffect(shadowCancel);
    buttons->addWidget(saveBtn);
    buttons->addWidget(cancelBtn);
    form->addRow(buttons);

    connect(cancelBtn, &QPushButton::clicked, &dlg, &QDialog::reject);
    connect(saveBtn, &QPushButton::clicked, [&]() {
        QString marque = marqueE->text().trimmed();
        QString modele = modeleE->text().trimmed();
        int annee = anneeE->value();

        if (marque.isEmpty() || modele.isEmpty()) {
            QMessageBox::warning(&dlg, "Erreur", "Marque et modÃ¨le sont requis.");
            return;
        }

        // Create a new vehicle instance with updated details
        Vehicule *newV = nullptr;
        if (type == "VOITURE") {
            int portes = portesE ? portesE->value() : 4;
            newV = new Voiture(marque.toStdString(), modele.toStdString(), annee, portes);
        } else if (type == "MOTO") {
            int cyl = cylE ? cylE->value() : 500;
            newV = new Moto(marque.toStdString(), modele.toStdString(), annee, cyl);
        } else if (type == "CAMION") {
            double ton = tonE ? tonE->value() : 10.0;
            newV = new Camion(marque.toStdString(), modele.toStdString(), annee, ton);
        } else {
            // Unknown type, do nothing
            QMessageBox::warning(&dlg, "Erreur", "Type de vÃ©hicule inconnu.");
            return;
        }

        // Replace old vehicle
        delete parkingEMSI[row];
        parkingEMSI[row] = newV;

        updateStatistics();
        refreshVehicleList();
        saveData();

        dlg.accept();
    });

    dlg.exec();
}

void MainWindow::showMessage(const QString &title, const QString &message) {
    QMessageBox::information(this, title, message);
}

void MainWindow::updateStatistics() {
    int totalVehicles = parkingEMSI.size();
    int voitureCount = 0;
    int motoCount = 0;
    int camionCount = 0;

    // Count vehicles by type using the reliable getType() method
    for (size_t i = 0; i < parkingEMSI.size(); ++i) {
        std::string type = parkingEMSI[i]->getType();
        if (type == "VOITURE") {
            voitureCount++;
        } else if (type == "MOTO") {
            motoCount++;
        } else if (type == "CAMION") {
            camionCount++;
        }
    }

    // Update statistics labels
    totalVehiclesLabel->setText(QString::number(totalVehicles));
    voituresCountLabel->setText(QString::number(voitureCount));
    motosCountLabel->setText(QString::number(motoCount));
    camionsCountLabel->setText(QString::number(camionCount));
}


// Persistence: save / load to JSON file in application directory
QString MainWindow::dataFilePath() {
    return QCoreApplication::applicationDirPath() + "/vehicles.json";
}

void MainWindow::saveData() {
    QJsonArray arr;
    for (size_t i = 0; i < parkingEMSI.size(); ++i) {
        Vehicule* v = parkingEMSI[i];
        QJsonObject obj;
        obj["type"] = QString::fromStdString(v->getType());
        obj["marque"] = QString::fromStdString(v->getMarque());
        obj["modele"] = QString::fromStdString(v->getModele());
        obj["annee"] = v->getAnnee();

        if (v->getType() == "VOITURE") {
            if (Voiture *vv = dynamic_cast<Voiture*>(v)) {
                obj["portes"] = vv->getNombrePortes();
            }
        } else if (v->getType() == "MOTO") {
            if (Moto *mm = dynamic_cast<Moto*>(v)) {
                obj["cylindree"] = mm->getCylindree();
            }
        } else if (v->getType() == "CAMION") {
            if (Camion *cc = dynamic_cast<Camion*>(v)) {
                obj["tonnage"] = cc->getTonnage();
            }
        }

        arr.append(obj);
    }

    QJsonDocument doc(arr);
    QFile f(dataFilePath());
    if (f.open(QFile::WriteOnly)) {
        f.write(doc.toJson(QJsonDocument::Indented));
        f.close();
    }
}

void MainWindow::loadData() {
    QFile f(dataFilePath());
    if (!f.exists()) return;
    if (f.open(QFile::ReadOnly)) {
        QByteArray data = f.readAll();
        f.close();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (!doc.isArray()) return;
        QJsonArray arr = doc.array();
        for (auto val : arr) {
            if (!val.isObject()) continue;
            QJsonObject obj = val.toObject();
            QString type = obj["type"].toString();
            QString marque = obj["marque"].toString();
            QString modele = obj["modele"].toString();
            int annee = obj["annee"].toInt();

            if (type == "VOITURE") {
                int portes = obj["portes"].toInt(4);
                parkingEMSI.push_back(new Voiture(marque.toStdString(), modele.toStdString(), annee, portes));
            } else if (type == "MOTO") {
                int cyl = obj["cylindree"].toInt(500);
                parkingEMSI.push_back(new Moto(marque.toStdString(), modele.toStdString(), annee, cyl));
            } else if (type == "CAMION") {
                double t = obj["tonnage"].toDouble(10.0);
                parkingEMSI.push_back(new Camion(marque.toStdString(), modele.toStdString(), annee, t));
            }
        }

        updateStatistics();
        refreshVehicleList();
    }
}

void MainWindow::closeEvent(QCloseEvent *event) {
    saveData();
    event->accept();
}


