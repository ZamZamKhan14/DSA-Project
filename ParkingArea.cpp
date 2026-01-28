#include "ParkingArea.h"

ParkingArea::ParkingArea(int areaId, int zoneId, int numSlots)
    : areaId(areaId), zoneId(zoneId), numSlots(numSlots), next(nullptr) {
    slots = new ParkingSlot*[numSlots];
    for (int i = 0; i < numSlots; ++i) {
        slots[i] = new ParkingSlot(i, zoneId);
    }
}

ParkingArea::~ParkingArea() {
    for (int i = 0; i < numSlots; ++i) {
        delete slots[i];
    }
    delete[] slots;
}

int ParkingArea::getAreaId() const {
    return areaId;
}

int ParkingArea::getZoneId() const {
    return zoneId;
}

int ParkingArea::getNumSlots() const {
    return numSlots;
}

int ParkingArea::getAvailableCount() const {
    int count = 0;
    for (int i = 0; i < numSlots; ++i) {
        if (slots[i]->isAvailable()) {
            count++;
        }
    }
    return count;
}

ParkingSlot* ParkingArea::getSlot(int slotIndex) {
    if (slotIndex >= 0 && slotIndex < numSlots) {
        return slots[slotIndex];
    }
    return nullptr;
}

ParkingSlot* ParkingArea::findAvailableSlot() {
    // First-available-slot strategy
    for (int i = 0; i < numSlots; ++i) {
        if (slots[i]->isAvailable()) {
            return slots[i];
        }
    }
    return nullptr;
}

ParkingArea* ParkingArea::getNext() const {
    return next;
}

void ParkingArea::setNext(ParkingArea* next) {
    this->next = next;
}
