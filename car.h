#ifndef CAR_H
#define CAR_H

#include "vehicle.h"

class Car : public Vehicle
{
private:
    int numberOfDoors;

public:
    Car(const QString& id, const QString& brand, const QString& model,
        double pricePerDay, int numberOfDoors, bool isRented = false);

    int getNumberOfDoors() const;
    void setNumberOfDoors(int doors);

    // Overriding base methods
    QString getVehicleType() const override;
    QString displayDetails() const override;
    double calculateRentalFee(int days) const override;
};

#endif // CAR_H

