#include "../include/ParkingRequest.h"
#include <iostream>

ParkingRequest::ParkingRequest(const char* vehicleId, int zoneId, int requestTime)
    : zoneId(zoneId), state(REQUESTED), allocatedZone(-1), allocatedArea(-1),
      allocatedSlot(-1), requestTime(requestTime), completeTime(0), crossZonePenalty(false) {
    strncpy(this->vehicleId, vehicleId, 19);
    this->vehicleId[19] = '\0';
}

const char* ParkingRequest::getVehicleId() const {
    return vehicleId;
}

int ParkingRequest::getZoneId() const {
    return zoneId;
}

RequestState ParkingRequest::getState() const {
    return state;
}

int ParkingRequest::getAllocatedZone() const {
    return allocatedZone;
}

int ParkingRequest::getAllocatedArea() const {
    return allocatedArea;
}

int ParkingRequest::getAllocatedSlot() const {
    return allocatedSlot;
}

int ParkingRequest::getRequestTime() const {
    return requestTime;
}

int ParkingRequest::getCompleteTime() const {
    return completeTime;
}

bool ParkingRequest::hasPenalty() const {
    return crossZonePenalty;
}

bool ParkingRequest::isValidTransition(RequestState newState) const {
    if (isTerminal()) return false;  // Terminal states cannot transition
    
    if (state == REQUESTED) {
        return newState == ALLOCATED || newState == CANCELLED;
    } else if (state == ALLOCATED) {
        return newState == OCCUPIED || newState == CANCELLED;
    } else if (state == OCCUPIED) {
        return newState == RELEASED;
    }
    return false;
}

bool ParkingRequest::transitionToAllocated(int allocatedZone, int areaIndex, int slotIndex, bool penalty) {
    if (!isValidTransition(ALLOCATED)) return false;
    
    state = ALLOCATED;
    this->allocatedZone = allocatedZone;
    this->allocatedArea = areaIndex;
    this->allocatedSlot = slotIndex;
    this->crossZonePenalty = penalty;
    return true;
}

bool ParkingRequest::transitionToOccupied() {
    if (!isValidTransition(OCCUPIED)) return false;
    state = OCCUPIED;
    return true;
}

bool ParkingRequest::transitionToReleased() {
    if (!isValidTransition(RELEASED)) return false;
    state = RELEASED;
    completeTime = (int)time(nullptr);
    return true;
}

bool ParkingRequest::transitionToCancelled() {
    if (isTerminal()) return false;
    state = CANCELLED;
    completeTime = (int)time(nullptr);
    return true;
}

bool ParkingRequest::isTerminal() const {
    return state == RELEASED || state == CANCELLED;
}

const char* ParkingRequest::getStateString() const {
    switch (state) {
        case REQUESTED: return "REQUESTED";
        case ALLOCATED: return "ALLOCATED";
        case OCCUPIED: return "OCCUPIED";
        case RELEASED: return "RELEASED";
        case CANCELLED: return "CANCELLED";
        default: return "UNKNOWN";
    }
}

void ParkingRequest::display() const {
    std::cout << "Request [" << vehicleId << "]: " << getStateString();
    if (state == ALLOCATED || state == OCCUPIED || state == RELEASED) {
        std::cout << " at Zone" << allocatedZone << "-Area" << allocatedArea 
                  << "-Slot" << allocatedSlot;
        if (crossZonePenalty) std::cout << " (CROSS-ZONE)";
    }
    std::cout << "\n";
}
