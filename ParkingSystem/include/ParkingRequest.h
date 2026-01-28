#ifndef PARKING_REQUEST_H
#define PARKING_REQUEST_H

#include <cstring>
#include <ctime>

// Enum for request states
enum RequestState {
    REQUESTED = 0,
    ALLOCATED = 1,
    OCCUPIED = 2,
    RELEASED = 3,
    CANCELLED = 4
};

class ParkingRequest {
public:
    ParkingRequest(const char* vehicleId, int zoneId, int requestTime = 0);
    
    // Getters
    const char* getVehicleId() const;
    int getZoneId() const;
    RequestState getState() const;
    int getAllocatedZone() const;
    int getAllocatedArea() const;
    int getAllocatedSlot() const;
    int getRequestTime() const;
    int getCompleteTime() const;
    bool hasPenalty() const;
    
    // State transitions
    bool transitionToAllocated(int allocatedZone, int areaIndex, int slotIndex, bool penalty = false);
    bool transitionToOccupied();
    bool transitionToReleased();
    bool transitionToCancelled();
    
    // Validation
    bool isValidTransition(RequestState newState) const;
    bool isTerminal() const;  // True if RELEASED or CANCELLED
    
    // Utilities
    void display() const;
    const char* getStateString() const;

private:
    char vehicleId[20];
    int zoneId;
    RequestState state;
    
    // Allocation details
    int allocatedZone;
    int allocatedArea;
    int allocatedSlot;
    
    // Timing and penalties
    int requestTime;
    int completeTime;
    bool crossZonePenalty;  // True if allocated to different zone
};

#endif
