#include "vehiclemanager.h"
#include "car.h"
#include "motorcycle.h"
#include <QFile>
#include <QTextStream>
#include <QStringList>
#include <QDebug>

VehicleManager::VehicleManager(const QString& filePath)
    : dataFilePath(filePath)
{
}

VehicleManager::~VehicleManager()
{
    clearAll();
}

void VehicleManager::clearAll()
{
    qDeleteAll(vehicles);
    vehicles.clear();
}

bool VehicleManager::addVehicle(Vehicle* vehicle)
{
    if (!vehicle) return false;

    // Find possible duplicate id first
    for (auto v : vehicles) {
        if (v->getId() == vehicle->getId()) {
            return false;   // If id already exists
        }
    }

    vehicles.append(vehicle);
    return true;
}

bool VehicleManager::removeVehicle(const QString& id)
{
    // Locate the specific vehicle using template
    auto it = findMatching(vehicles, [&id](Vehicle* v) { return v->getId() == id; });
    if (it == vehicles.end()) return false;

    Vehicle* v = *it;
    if (v->getIsRented()) {
        // Implemeted so you cannot remove a vehicle that's currently rented
        return false;
    }

    delete v;
    vehicles.erase(it);
    return true;
}

Vehicle* VehicleManager::findVehicle(const QString& id) const
{
    // Manual loop used for variety
    for (int i = 0; i < vehicles.size(); ++i) {
        if (vehicles[i]->getId() == id)
            return vehicles[i];
    }
    return nullptr;
}

bool VehicleManager::rentVehicle(const QString& id, int days, double& costOut)
{
    Vehicle* v = findVehicle(id);
    if (!v || v->getIsRented() || days <= 0) return false;

    costOut = v->calculateRentalFee(days);
    v->setIsRented(true);
    return true;
}

bool VehicleManager::returnVehicle(const QString& id)
{
    Vehicle* v = findVehicle(id);
    if (!v || !v->getIsRented()) return false;

    v->setIsRented(false);
    return true;
}

QList<Vehicle*> VehicleManager::getAllVehicles() const
{
    return vehicles;
}

int VehicleManager::countAvailableVehicles() const
{
    int count = 0;
    QListIterator<Vehicle*> it(vehicles);
    while (it.hasNext()) {
        if (!it.next()->getIsRented()) count++;
    }
    return count;
}

double VehicleManager::totalActiveRevenue() const
{
    double total = 0.0;
    for (const auto v : vehicles) {
        if (v->getIsRented())
            total += v->getPricePerDay();   // only the daily rate
    }
    return total;
}

// Read from the data file
bool VehicleManager::loadFromFile()
{
    QFile file(dataFilePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "ERROR!!! Could not open file for reading:" << dataFilePath;
        return false;
    }

    clearAll();   // start afresh

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty() || line.startsWith('#')) continue;

        QStringList parts = line.split('|');
        if (parts.size() < 7) continue; 

        QString type = parts[0].trimmed();
        QString id = parts[1].trimmed();
        QString brand = parts[2].trimmed();
        QString model = parts[3].trimmed();
        double price = parts[4].trimmed().toDouble();
        bool rented = (parts[5].trimmed().toInt() != 0);
        int extra = parts[6].trimmed().toInt();

        Vehicle* v = nullptr;
        if (type == "Car") {
            v = new Car(id, brand, model, price, extra, rented);
        } else if (type == "Motorcycle") {
            v = new Motorcycle(id, brand, model, price, extra, rented);
        }

        if (v) {
            vehicles.append(v);
        }
    }

    file.close();
    return true;
}

// All vehicles written back to file
bool VehicleManager::saveToFile() const
{
    QFile file(dataFilePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "ERROR!!! Could not open file for writing:" << dataFilePath;
        return false;
    }

    QTextStream out(&file);
    out << "# Vehicle Rental Data\n";
    for (const auto v : vehicles) {
        QString rentedStr = v->getIsRented() ? "1" : "0";
        int extra = 0;
        // Casting to finfd the specific attribute
        if (v->getVehicleType() == "Car") {
            Car* c = dynamic_cast<Car*>(v);
            if (c) extra = c->getNumberOfDoors();
        } else if (v->getVehicleType() == "Motorcycle") {
            Motorcycle* m = dynamic_cast<Motorcycle*>(v);
            if (m) extra = m->getEngineCapacityCC();
        }

        out << v->getVehicleType() << "|"
            << v->getId() << "|"
            << v->getBrand() << "|"
            << v->getModel() << "|"
            << v->getPricePerDay() << "|"
            << rentedStr << "|"
            << extra << "\n";
    }

    file.close();
    return true;
}

