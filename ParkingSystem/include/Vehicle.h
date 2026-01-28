#ifndef VEHICLE_H
#define VEHICLE_H

#include <cstring>

class Vehicle {
public:
    Vehicle(const char* licensePlate, int preferredZone);
    
    const char* getLicensePlate() const;
    int getPreferredZone() const;
    void setPreferredZone(int zone);
    
    void display() const;

private:
    char licensePlate[20];
    int preferredZone;
};

#endif
