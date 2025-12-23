#include "vehicule.h"
#include <QDateTime>

Vehicule::Vehicule()
    : m_name(""), m_model(""), m_licensePlate(""), m_year(0),
      m_status("Active"), m_mileage(0), m_driver(""), 
      m_dateAdded(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"))
{
}

Vehicule::Vehicule(const QString &name, const QString &model, const QString &licensePlate,
                   int year, const QString &status, int mileage, const QString &driver,
                   const QString &dateAdded)
    : m_name(name), m_model(model), m_licensePlate(licensePlate), m_year(year),
      m_status(status), m_mileage(mileage), m_driver(driver),
      m_dateAdded(dateAdded.isEmpty() ? QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") : dateAdded)
{
}
