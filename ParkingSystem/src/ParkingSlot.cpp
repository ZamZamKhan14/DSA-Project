#include "../include/ParkingSlot.h"

ParkingSlot::ParkingSlot(int slotId, int zoneId) 
    : slotId(slotId), zoneId(zoneId), available(true) {}

int ParkingSlot::getSlotId() const {
    return slotId;
}

int ParkingSlot::getZoneId() const {
    return zoneId;
}

bool ParkingSlot::isAvailable() const {
    return available;
}

void ParkingSlot::setAvailable(bool available) {
    this->available = available;
}

void ParkingSlot::setZoneId(int zoneId) {
    this->zoneId = zoneId;
}
