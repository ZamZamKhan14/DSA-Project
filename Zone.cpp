#include "Zone.h"

Zone::Zone(int zoneId)
    : zoneId(zoneId), areaListHead(nullptr), areaCount(0), neighborCount(0) {}

Zone::~Zone() {
    ParkingArea* current = areaListHead;
    while (current != nullptr) {
        ParkingArea* temp = current;
        current = current->getNext();
        delete temp;
    }
}

int Zone::getZoneId() const {
    return zoneId;
}

void Zone::addArea(ParkingArea* area) {
    if (areaListHead == nullptr) {
        areaListHead = area;
    } else {
        ParkingArea* current = areaListHead;
        while (current->getNext() != nullptr) {
            current = current->getNext();
        }
        current->setNext(area);
    }
    areaCount++;
}

ParkingArea* Zone::getFirstArea() const {
    return areaListHead;
}

int Zone::getAreaCount() const {
    return areaCount;
}

int Zone::getTotalAvailableSlots() const {
    int totalAvailable = 0;
    ParkingArea* current = areaListHead;
    while (current != nullptr) {
        totalAvailable += current->getAvailableCount();
        current = current->getNext();
    }
    return totalAvailable;
}

int Zone::getTotalSlots() const {
    int totalSlots = 0;
    ParkingArea* current = areaListHead;
    while (current != nullptr) {
        totalSlots += current->getNumSlots();
        current = current->getNext();
    }
    return totalSlots;
}

void Zone::addNeighbor(int neighborZoneId) {
    if (neighborCount < MAX_ZONES) {
        neighbors[neighborCount++] = neighborZoneId;
    }
}

int* Zone::getNeighbors() const {
    return (int*)neighbors;
}

int Zone::getNeighborCount() const {
    return neighborCount;
}
