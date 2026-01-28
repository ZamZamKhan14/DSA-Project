#include "../include/Vehicle.h"
#include <iostream>

Vehicle::Vehicle(const char* licensePlate, int preferredZone)
    : preferredZone(preferredZone) {
    strncpy(this->licensePlate, licensePlate, 19);
    this->licensePlate[19] = '\0';
}

const char* Vehicle::getLicensePlate() const {
    return licensePlate;
}

int Vehicle::getPreferredZone() const {
    return preferredZone;
}

void Vehicle::setPreferredZone(int zone) {
    this->preferredZone = zone;
}

void Vehicle::display() const {
    std::cout << "Vehicle: " << licensePlate << " (Preferred Zone: " 
              << preferredZone << ")\n";
}
