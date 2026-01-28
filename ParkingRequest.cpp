#include "ParkingRequest.h"

ParkingRequest::ParkingRequest(int vehicleId, int requestedZone, long long requestTime)
    : vehicleId(vehicleId), requestedZone(requestedZone), requestTime(requestTime),
      occupiedTime(0), releasedTime(0), currentState(RequestState::REQUESTED),
      penaltyFlag(false), allocatedSlotId(-1), allocatedZoneId(-1) {}

int ParkingRequest::getVehicleId() const {
    return vehicleId;
}

int ParkingRequest::getRequestedZone() const {
    return requestedZone;
}

long long ParkingRequest::getRequestTime() const {
    return requestTime;
}

long long ParkingRequest::getOccupiedTime() const {
    return occupiedTime;
}

long long ParkingRequest::getReleasedTime() const {
    return releasedTime;
}

RequestState ParkingRequest::getState() const {
    return currentState;
}

bool ParkingRequest::isPenalized() const {
    return penaltyFlag;
}

int ParkingRequest::getAllocatedSlotId() const {
    return allocatedSlotId;
}

int ParkingRequest::getAllocatedZoneId() const {
    return allocatedZoneId;
}

void ParkingRequest::setState(RequestState newState) {
    currentState = newState;
}

void ParkingRequest::setPenaltyFlag(bool penalty) {
    penaltyFlag = penalty;
}

void ParkingRequest::setAllocatedSlot(int slotId, int zoneId) {
    allocatedSlotId = slotId;
    allocatedZoneId = zoneId;
}

void ParkingRequest::setOccupiedTime(long long time) {
    occupiedTime = time;
}

void ParkingRequest::setReleasedTime(long long time) {
    releasedTime = time;
}

bool ParkingRequest::canTransitionTo(RequestState newState) const {
    // Strict state machine enforcement
    switch (currentState) {
        case RequestState::REQUESTED:
            return (newState == RequestState::ALLOCATED || newState == RequestState::CANCELLED);
        case RequestState::ALLOCATED:
            return (newState == RequestState::OCCUPIED || newState == RequestState::CANCELLED);
        case RequestState::OCCUPIED:
            return (newState == RequestState::RELEASED);
        case RequestState::RELEASED:
            return false;  // Terminal state
        case RequestState::CANCELLED:
            return false;  // Terminal state
        default:
            return false;
    }
}
