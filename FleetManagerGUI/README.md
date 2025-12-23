# EMSI Fleet Manager GUI

A professional graphical interface for the vehicle management system, built with Qt.

## Requirements

- Qt 5.12 or higher
- Visual Studio 2015 or later (with cl.exe compiler)
- CMake 3.16+ (optional, for CMake builds)

## Installation

### 1. Install Qt
- Download Qt from: https://www.qt.io/download
- Install Qt 5 (or Qt 6) with the MSVC compiler support

### 2. Build the Application

#### Option A: Using Qt Creator (Easiest)
1. Open Qt Creator
2. File → Open File or Project → Select `FleetManagerGUI.pro`
3. Select your kit (MSVC compiler)
4. Click Build → Build Project
5. Run the application

#### Option B: Using Command Line
```powershell
cd c:\Users\zikor\OneDrive\Bureau\fleet_manager_project\FleetManagerGUI

# Set Qt path (adjust to your Qt installation)
$env:Path = "C:\Qt\5.15.2\msvc2019_64\bin;$env:Path"

# Generate build files
qmake FleetManagerGUI.pro

# Build
nmake

# Run
release\FleetManagerGUI.exe
```

## Features

✓ **Add Vehicles**
  - Voiture (Car) - with number of doors
  - Moto (Motorcycle) - with engine displacement
  - Camion (Truck) - with cargo capacity

✓ **Vehicle Management**
  - View all vehicles in the garage
  - Remove vehicles from the list
  - Clear input fields

✓ **Professional UI**
  - Modern, clean interface
  - Real-time vehicle count
  - Status bar showing system state
  - Color-coded buttons by vehicle type

## File Structure

```
FleetManagerGUI/
├── FleetManagerGUI.pro      # Qt project file
├── main.cpp                 # Application entry point
├── mainwindow.h            # Main window header
├── mainwindow.cpp          # Main window implementation
├── vehicule.h              # Vehicle classes (Voiture, Moto, Camion)
└── vehicule.cpp            # Vehicle implementations
```

## Usage

1. **Add a Vehicle:**
   - Enter Marque (Brand)
   - Enter Modèle (Model)
   - Select Année (Year)
   - Set type-specific specifications
   - Click the corresponding "Ajouter" button

2. **View Vehicles:**
   - All vehicles appear in the right panel
   - Click "Rafraîchir" to update the list

3. **Remove a Vehicle:**
   - Select a vehicle from the list
   - Click "Supprimer sélection"

4. **Clear Fields:**
   - Click "Effacer les champs"

## Notes

- The application maintains a complete vehicle list in memory
- All vehicles are properly deallocated on application exit
- French interface to match the original console application
