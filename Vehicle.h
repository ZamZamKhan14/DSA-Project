#ifndef VEHICLE_H
#define VEHICLE_H

class Vehicle {
public:
    Vehicle(int vehicleId, int preferredZone);
    
    int getVehicleId() const;
    int getPreferredZone() const;

private:
    int vehicleId;
    int preferredZone;
};

#endif
