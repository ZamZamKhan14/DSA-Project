#include "AllocationEngine.h"

AllocationEngine::AllocationEngine(int maxZones)
    : maxZones(maxZones), recordCount(0) {
    zones = new Zone*[maxZones];
    for (int i = 0; i < maxZones; ++i) {
        zones[i] = nullptr;
    }
    records = new AllocationRecord[MAX_ALLOCATION_RECORDS];
}

AllocationEngine::~AllocationEngine() {
    delete[] zones;
    delete[] records;
}

void AllocationEngine::addZone(Zone* zone) {
    if (zone != nullptr && zone->getZoneId() < maxZones) {
        zones[zone->getZoneId()] = zone;
    }
}

Zone* AllocationEngine::getZone(int zoneId) {
    if (zoneId >= 0 && zoneId < maxZones) {
        return zones[zoneId];
    }
    return nullptr;
}

ParkingSlot* AllocationEngine::findSlotInZone(Zone* zone) {
    if (zone == nullptr) return nullptr;
    
    ParkingArea* current = zone->getFirstArea();
    while (current != nullptr) {
        ParkingSlot* slot = current->findAvailableSlot();
        if (slot != nullptr) {
            return slot;
        }
        current = current->getNext();
    }
    return nullptr;
}

ParkingSlot* AllocationEngine::findSlotInAdjacentZones(int requestedZoneId, Zone** allZones, bool& foundPenalty) {
    // Search adjacent zones for available slots
    Zone* requestedZone = allZones[requestedZoneId];
    if (requestedZone == nullptr) return nullptr;
    
    int* neighbors = requestedZone->getNeighbors();
    int neighborCount = requestedZone->getNeighborCount();
    
    for (int i = 0; i < neighborCount; ++i) {
        int neighborId = neighbors[i];
        Zone* neighborZone = allZones[neighborId];
        if (neighborZone != nullptr) {
            ParkingSlot* slot = findSlotInZone(neighborZone);
            if (slot != nullptr) {
                foundPenalty = true;
                return slot;
            }
        }
    }
    return nullptr;
}

bool AllocationEngine::allocateParking(ParkingRequest* request, Zone** zones) {
    int vehicleId = request->getVehicleId();
    int requestedZoneId = request->getRequestedZone();
    
    // Verify state transition
    if (!request->canTransitionTo(RequestState::ALLOCATED)) {
        return false;
    }
    
    Zone* requestedZone = zones[requestedZoneId];
    if (requestedZone == nullptr) {
        return false;
    }
    
    // Step 1: Try to allocate in requested zone (first-available strategy)
    ParkingSlot* allocatedSlot = findSlotInZone(requestedZone);
    bool isPenalized = false;
    
    // Step 2: If no slot in requested zone, try adjacent zones
    if (allocatedSlot == nullptr) {
        allocatedSlot = findSlotInAdjacentZones(requestedZoneId, zones, isPenalized);
    }
    
    // Step 3: If still no slot found, allocation fails
    if (allocatedSlot == nullptr) {
        return false;
    }
    
    // Step 4: Mark slot as occupied and update request
    allocatedSlot->setAvailable(false);
    request->setState(RequestState::ALLOCATED);
    request->setAllocatedSlot(allocatedSlot->getSlotId(), allocatedSlot->getZoneId());
    request->setPenaltyFlag(isPenalized);
    
    // Step 5: Record allocation for rollback
    AllocationRecord record;
    record.vehicleId = vehicleId;
    record.slotId = allocatedSlot->getSlotId();
    record.allocatedZoneId = allocatedSlot->getZoneId();
    record.requestedZoneId = requestedZoneId;
    record.wasPenalized = isPenalized;
    record.previousSlotState = 0;  // Was available
    
    recordAllocation(record);
    
    return true;
}

bool AllocationEngine::deallocateParking(ParkingRequest* request) {
    if (request == nullptr) {
        return false;
    }
    
    // Verify state transition
    if (!request->canTransitionTo(RequestState::CANCELLED)) {
        return false;
    }
    
    int allocatedZoneId = request->getAllocatedZoneId();
    int allocatedSlotId = request->getAllocatedSlotId();
    
    Zone* zone = zones[allocatedZoneId];
    if (zone == nullptr) {
        return false;
    }
    
    // Find and release the slot
    ParkingArea* current = zone->getFirstArea();
    while (current != nullptr) {
        ParkingSlot* slot = current->getSlot(allocatedSlotId);
        if (slot != nullptr) {
            slot->setAvailable(true);
            request->setState(RequestState::CANCELLED);
            return true;
        }
        current = current->getNext();
    }
    
    return false;
}

void AllocationEngine::recordAllocation(const AllocationRecord& record) {
    if (recordCount < MAX_ALLOCATION_RECORDS) {
        records[recordCount++] = record;
    }
}

int AllocationEngine::getAllocationCount() const {
    return recordCount;
}

AllocationRecord* AllocationEngine::getAllocationRecords() {
    return records;
}
