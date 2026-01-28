#include "../include/Zone.h"
#include <iostream>

Zone::Zone(int zoneId, int numAreas, int slotsPerArea)
    : zoneId(zoneId), numAreas(numAreas), slotsPerArea(slotsPerArea), 
      firstArea(nullptr), numAdjacentZones(0) {
    
    // Initialize linked list of areas
    ParkingArea* current = nullptr;
    for (int i = 0; i < numAreas; i++) {
        ParkingArea* newArea = new ParkingArea(i, zoneId, slotsPerArea);
        if (firstArea == nullptr) {
            firstArea = newArea;
        } else {
            current->setNext(newArea);
        }
        current = newArea;
    }
    
    // Initialize adjacency array
    for (int i = 0; i < MAX_ZONES; i++) {
        adjacentZones[i] = -1;
    }
}

Zone::~Zone() {
    ParkingArea* current = firstArea;
    while (current != nullptr) {
        ParkingArea* next = current->getNext();
        delete current;
        current = next;
    }
}

int Zone::getZoneId() const {
    return zoneId;
}

int Zone::getTotalCapacity() const {
    return numAreas * slotsPerArea;
}

int Zone::getAvailableSlots() const {
    int available = 0;
    ParkingArea* current = firstArea;
    while (current != nullptr) {
        available += current->getAvailableCount();
        current = current->getNext();
    }
    return available;
}

double Zone::getUtilizationRate() const {
    return (double)(getTotalCapacity() - getAvailableSlots()) / getTotalCapacity();
}

ParkingArea* Zone::getFirstArea() const {
    return firstArea;
}

int Zone::getNumAreas() const {
    return numAreas;
}

void Zone::addAdjacentZone(int zoneId) {
    if (numAdjacentZones < MAX_ZONES) {
        adjacentZones[numAdjacentZones++] = zoneId;
    }
}

int* Zone::getAdjacentZones() const {
    return (int*)adjacentZones;
}

int Zone::getNumAdjacentZones() const {
    return numAdjacentZones;
}

int Zone::findAvailableSlot() {
    ParkingArea* current = firstArea;
    int areaIndex = 0;
    while (current != nullptr) {
        int slotIndex = current->findAvailableSlot();
        if (slotIndex != -1) {
            return areaIndex * 1000 + slotIndex;  // Encode area and slot
        }
        current = current->getNext();
        areaIndex++;
    }
    return -1;
}

bool Zone::allocateSlot(int areaIndex, int slotIndex) {
    ParkingArea* current = firstArea;
    for (int i = 0; i < areaIndex && current != nullptr; i++) {
        current = current->getNext();
    }
    if (current != nullptr) {
        return current->allocateSlot(slotIndex);
    }
    return false;
}

bool Zone::releaseSlot(int areaIndex, int slotIndex) {
    ParkingArea* current = firstArea;
    for (int i = 0; i < areaIndex && current != nullptr; i++) {
        current = current->getNext();
    }
    if (current != nullptr) {
        return current->releaseSlot(slotIndex);
    }
    return false;
}

void Zone::display() const {
    std::cout << "Zone " << zoneId << " (" << getAvailableSlots() << "/" 
              << getTotalCapacity() << " available, " 
              << (int)(getUtilizationRate() * 100) << "% utilized):\n";
    
    ParkingArea* current = firstArea;
    while (current != nullptr) {
        current->display();
        current = current->getNext();
    }
}
