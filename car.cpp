#include "car.h"

Car::Car(const QString& id, const QString& brand, const QString& model,
         double pricePerDay, int numberOfDoors, bool isRented)
    : Vehicle(id, brand, model, pricePerDay, isRented),
      numberOfDoors(numberOfDoors)
{
}

int Car::getNumberOfDoors() const { return numberOfDoors; }
void Car::setNumberOfDoors(int doors) { numberOfDoors = doors; }

QString Car::getVehicleType() const { return "Car"; }

QString Car::displayDetails() const
{
    // Appended door count to the generic details
    QString base = Vehicle::displayDetails();
    return base + QString(" | Doors: %1").arg(numberOfDoors);
}

double Car::calculateRentalFee(int days) const
{
    // Allowed 10% discount for rentals of 7 days plus
    double fee = getPricePerDay() * days;
    if (days >= 7)
        fee *= 0.9;
    return fee;
}

