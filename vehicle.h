#ifndef VEHICLE_H
#define VEHICLE_H

#include <QString>

// Abstract base class for all vehicles
class Vehicle
{
private:
    QString id;
    QString brand;
    QString model;
    double pricePerDay;
    bool isRented;   // Rental status

public:
    Vehicle(const QString& id, const QString& brand, const QString& model,
            double pricePerDay, bool isRented = false);
    virtual ~Vehicle();   // Implemented for polymorphism

    // Using getters/setters
    QString getId() const;
    void setId(const QString& newId);

    QString getBrand() const;
    void setBrand(const QString& newBrand);

    QString getModel() const;
    void setModel(const QString& newModel);

    double getPricePerDay() const;
    void setPricePerDay(double newPrice);

    bool getIsRented() const;
    void setIsRented(bool rented);

    // Overridden
    virtual QString getVehicleType() const = 0;
    virtual QString displayDetails() const;
    virtual double calculateRentalFee(int days) const = 0;
};

#endif // VEHICLE_H

