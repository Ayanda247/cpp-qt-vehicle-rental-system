#include "vehicle.h"

Vehicle::Vehicle(const QString& id, const QString& brand, const QString& model,
                 double pricePerDay, bool isRented)
    : id(id), brand(brand), model(model), pricePerDay(pricePerDay), isRented(isRented)
{
}

Vehicle::~Vehicle() {}

QString Vehicle::getId() const { return id; }
void Vehicle::setId(const QString& newId) { id = newId; }

QString Vehicle::getBrand() const { return brand; }
void Vehicle::setBrand(const QString& newBrand) { brand = newBrand; }

QString Vehicle::getModel() const { return model; }
void Vehicle::setModel(const QString& newModel) { model = newModel; }

double Vehicle::getPricePerDay() const { return pricePerDay; }
void Vehicle::setPricePerDay(double newPrice)
{
    if (newPrice >= 0.0)
        pricePerDay = newPrice;
}

bool Vehicle::getIsRented() const { return isRented; }
void Vehicle::setIsRented(bool rented) { isRented = rented; }

// Basic info string that derived classes extend
QString Vehicle::displayDetails() const
{
    return QString("ID: %1 | %2 %3 | Price/Day: R%4 | Status: %5")
        .arg(id)
        .arg(brand)
        .arg(model)
        .arg(QString::number(pricePerDay, 'f', 2))
        .arg(isRented ? "Rented" : "Available");
}