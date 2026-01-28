#include "../include/ParkingArea.h"
#include <iostream>

ParkingArea::ParkingArea(int areaId, int zoneId, int capacity)
    : areaId(areaId), zoneId(zoneId), capacity(capacity), next(nullptr) {
    slots = new ParkingSlot*[capacity];
    for (int i = 0; i < capacity; i++) {
        slots[i] = new ParkingSlot(i, zoneId);
    }
}

ParkingArea::~ParkingArea() {
    for (int i = 0; i < capacity; i++) {
        delete slots[i];
    }
    delete[] slots;
}

ParkingArea* ParkingArea::getNext() const {
    return next;
}

void ParkingArea::setNext(ParkingArea* next) {
    this->next = next;
}

int ParkingArea::getAreaId() const {
    return areaId;
}

int ParkingArea::getZoneId() const {
    return zoneId;
}

int ParkingArea::getCapacity() const {
    return capacity;
}

int ParkingArea::getAvailableCount() const {
    int count = 0;
    for (int i = 0; i < capacity; i++) {
        if (slots[i]->isAvailable()) count++;
    }
    return count;
}

int ParkingArea::findAvailableSlot() {
    for (int i = 0; i < capacity; i++) {
        if (slots[i]->isAvailable()) {
            return i;
        }
    }
    return -1;
}

ParkingSlot* ParkingArea::getSlot(int slotIndex) {
    if (slotIndex >= 0 && slotIndex < capacity) {
        return slots[slotIndex];
    }
    return nullptr;
}

bool ParkingArea::allocateSlot(int slotIndex) {
    if (slotIndex >= 0 && slotIndex < capacity && slots[slotIndex]->isAvailable()) {
        slots[slotIndex]->setAvailable(false);
        return true;
    }
    return false;
}

bool ParkingArea::releaseSlot(int slotIndex) {
    if (slotIndex >= 0 && slotIndex < capacity && !slots[slotIndex]->isAvailable()) {
        slots[slotIndex]->setAvailable(true);
        return true;
    }
    return false;
}

void ParkingArea::display() const {
    std::cout << "  Area " << areaId << " (Zone " << zoneId << "): " 
              << getAvailableCount() << "/" << capacity << " available\n";
}
