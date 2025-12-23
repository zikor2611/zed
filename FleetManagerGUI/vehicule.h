#ifndef VEHICULE_H
#define VEHICULE_H

#include <QString>
#include <QDateTime>

class Vehicule
{
public:
    Vehicule();
    Vehicule(const QString &name, const QString &model, const QString &licensePlate,
             int year, const QString &status, int mileage, const QString &driver,
             const QString &dateAdded = "");
    
    // Getters
    QString getName() const { return m_name; }
    QString getModel() const { return m_model; }
    QString getLicensePlate() const { return m_licensePlate; }
    int getYear() const { return m_year; }
    QString getStatus() const { return m_status; }
    int getMileage() const { return m_mileage; }
    QString getDriver() const { return m_driver; }
    QString getDateAdded() const { return m_dateAdded; }
    
    // Setters
    void setName(const QString &name) { m_name = name; }
    void setModel(const QString &model) { m_model = model; }
    void setLicensePlate(const QString &licensePlate) { m_licensePlate = licensePlate; }
    void setYear(int year) { m_year = year; }
    void setStatus(const QString &status) { m_status = status; }
    void setMileage(int mileage) { m_mileage = mileage; }
    void setDriver(const QString &driver) { m_driver = driver; }
    void setDateAdded(const QString &dateAdded) { m_dateAdded = dateAdded; }
    
 private:
    QString m_name;
    QString m_model;
    QString m_licensePlate;
    int m_year;
    QString m_status;
    int m_mileage;
    QString m_driver;
    QString m_dateAdded;
};

#endif // VEHICULE_H
