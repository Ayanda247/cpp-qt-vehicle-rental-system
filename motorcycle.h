#ifndef MOTORCYCLE_H
#define MOTORCYCLE_H

#include "vehicle.h"

class Motorcycle : public Vehicle
{
private:
    int engineCapacityCC;   // Shows the engine displacement in cc

public:
    Motorcycle(const QString& id, const QString& brand, const QString& model,
               double pricePerDay, int engineCapacityCC, bool isRented = false);

    int getEngineCapacityCC() const;
    void setEngineCapacityCC(int cc);

    // Overrides
    QString getVehicleType() const override;
    QString displayDetails() const override;
    double calculateRentalFee(int days) const override;
};

#endif // MOTORCYCLE_H

