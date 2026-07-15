#include "motorcycle.h"

Motorcycle::Motorcycle(const QString& id, const QString& brand, const QString& model,
                       double pricePerDay, int engineCapacityCC, bool isRented)
    : Vehicle(id, brand, model, pricePerDay, isRented),
      engineCapacityCC(engineCapacityCC)
{
}

int Motorcycle::getEngineCapacityCC() const { return engineCapacityCC; }
void Motorcycle::setEngineCapacityCC(int cc) { engineCapacityCC = cc; }

QString Motorcycle::getVehicleType() const { return "Motorcycle"; }

QString Motorcycle::displayDetails() const
{
    QString base = Vehicle::displayDetails();
    return base + QString(" | Engine: %1 cc").arg(engineCapacityCC);
}

double Motorcycle::calculateRentalFee(int days) const
{
    double fee = getPricePerDay() * days;
    // Added surcharge of R15/day for bigger engines
    if (engineCapacityCC > 600)
        fee += 15.0 * days;
    return fee;
}

