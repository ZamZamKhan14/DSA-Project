#include "Vehicle.h"

Vehicle::Vehicle(int vehicleId, int preferredZone)
    : vehicleId(vehicleId), preferredZone(preferredZone) {}

int Vehicle::getVehicleId() const {
    return vehicleId;
}

int Vehicle::getPreferredZone() const {
    return preferredZone;
}
