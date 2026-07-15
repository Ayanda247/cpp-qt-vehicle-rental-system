#ifndef VEHICLEMANAGER_H
#define VEHICLEMANAGER_H

#include <QList>
#include <QString>
#include "vehicle.h"

// Template function 
// Implemented to simplify and not use manual loops everywhere
template <typename Container, typename Predicate>
typename Container::iterator findMatching(Container& container, Predicate pred)
{
    for (auto it = container.begin(); it != container.end(); ++it) {
        if (pred(*it))
            return it;
    }
    return container.end();
}

// main class for managing all vehicles
class VehicleManager
{
private:
    QList<Vehicle*> vehicles;     // stores all vehicle objects
    QString dataFilePath;

public:
    VehicleManager(const QString& filePath = "vehicles.txt");
    ~VehicleManager();

    // CRUD operations
    bool addVehicle(Vehicle* vehicle);
    bool removeVehicle(const QString& id);
    Vehicle* findVehicle(const QString& id) const;

    // Shows cost using costOut reference
    bool rentVehicle(const QString& id, int days, double& costOut);
    bool returnVehicle(const QString& id);

    // Summaries and list access
    QList<Vehicle*> getAllVehicles() const;
    int countAvailableVehicles() const;
    double totalActiveRevenue() const;   // Total foor rented vehicles daily rates

    bool loadFromFile();
    bool saveToFile() const;

    void clearAll();   // Freeing memory by deleting all vehicles
};

#endif // VEHICLEMANAGER_H