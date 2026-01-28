#include "../include/AllocationEngine.h"
#include <iostream>

AllocationEngine::AllocationEngine(Zone** zones, int numZones)
    : zones(zones), numZones(numZones) {}

AllocationEngine::~AllocationEngine() {}

bool AllocationEngine::allocateParking(ParkingRequest* request) {
    int preferredZone = request->getZoneId();
    
    // Try preferred zone first
    if (allocateToZone(request, preferredZone, false)) {
        return true;
    }
    
    // Try adjacent zones with penalty
    if (preferredZone >= 0 && preferredZone < numZones) {
        Zone* zone = zones[preferredZone];
        int* adjacentZones = zone->getAdjacentZones();
        int numAdjacent = zone->getNumAdjacentZones();
        
        for (int i = 0; i < numAdjacent; i++) {
            int adjZone = adjacentZones[i];
            if (adjZone >= 0 && adjZone < numZones) {
                if (allocateToZone(request, adjZone, true)) {
                    return true;
                }
            }
        }
    }
    
    return false;
}

bool AllocationEngine::allocateToZone(ParkingRequest* request, int targetZone, bool crossZonePenalty) {
    if (targetZone < 0 || targetZone >= numZones) return false;
    
    Zone* zone = zones[targetZone];
    int slotInfo = zone->findAvailableSlot();
    
    if (slotInfo == -1) return false;
    
    int areaIndex = slotInfo / 1000;
    int slotIndex = slotInfo % 1000;
    
    if (zone->allocateSlot(areaIndex, slotIndex)) {
        return request->transitionToAllocated(targetZone, areaIndex, slotIndex, crossZonePenalty);
    }
    
    return false;
}

bool AllocationEngine::releaseParkingSlot(ParkingRequest* request) {
    if (request->getAllocatedZone() < 0 || request->getAllocatedZone() >= numZones) {
        return false;
    }
    
    Zone* zone = zones[request->getAllocatedZone()];
    return zone->releaseSlot(request->getAllocatedArea(), request->getAllocatedSlot());
}

int AllocationEngine::findAvailableSlotInZone(int zoneId) {
    if (zoneId < 0 || zoneId >= numZones) return -1;
    return zones[zoneId]->findAvailableSlot();
}

int AllocationEngine::findAvailableSlotInAdjacentZones(int zoneId) {
    if (zoneId < 0 || zoneId >= numZones) return -1;
    
    Zone* zone = zones[zoneId];
    int* adjacentZones = zone->getAdjacentZones();
    int numAdjacent = zone->getNumAdjacentZones();
    
    for (int i = 0; i < numAdjacent; i++) {
        int adjZone = adjacentZones[i];
        if (adjZone >= 0 && adjZone < numZones) {
            int slot = zones[adjZone]->findAvailableSlot();
            if (slot != -1) return adjZone;
        }
    }
    
    return -1;
}

int AllocationEngine::getZoneUtilization(int zoneId) const {
    if (zoneId < 0 || zoneId >= numZones) return -1;
    return (int)(zones[zoneId]->getUtilizationRate() * 100);
}

int AllocationEngine::getTotalAvailableSlots() const {
    int total = 0;
    for (int i = 0; i < numZones; i++) {
        total += zones[i]->getAvailableSlots();
    }
    return total;
}

int AllocationEngine::getTotalOccupiedSlots() const {
    int total = 0;
    for (int i = 0; i < numZones; i++) {
        total += zones[i]->getTotalCapacity() - zones[i]->getAvailableSlots();
    }
    return total;
}

double AllocationEngine::getSystemUtilization() const {
    int totalCapacity = 0;
    for (int i = 0; i < numZones; i++) {
        totalCapacity += zones[i]->getTotalCapacity();
    }
    return totalCapacity > 0 ? (double)getTotalOccupiedSlots() / totalCapacity : 0.0;
}

void AllocationEngine::displayAllocationStatus() const {
    std::cout << "\n=== Allocation Engine Status ===\n";
    std::cout << "Total Available Slots: " << getTotalAvailableSlots() << "\n";
    std::cout << "Total Occupied Slots: " << getTotalOccupiedSlots() << "\n";
    std::cout << "System Utilization: " << (int)(getSystemUtilization() * 100) << "%\n";
    std::cout << "================================\n\n";
}
