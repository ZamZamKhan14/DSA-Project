#ifndef PARKING_REQUEST_H
#define PARKING_REQUEST_H

// Request state enumeration
enum class RequestState {
    REQUESTED = 0,
    ALLOCATED = 1,
    OCCUPIED = 2,
    RELEASED = 3,
    CANCELLED = 4
};

class ParkingRequest {
public:
    ParkingRequest(int vehicleId, int requestedZone, long long requestTime);
    
    int getVehicleId() const;
    int getRequestedZone() const;
    long long getRequestTime() const;
    long long getOccupiedTime() const;
    long long getReleasedTime() const;
    RequestState getState() const;
    bool isPenalized() const;
    int getAllocatedSlotId() const;
    int getAllocatedZoneId() const;
    
    void setState(RequestState newState);
    void setPenaltyFlag(bool penalty);
    void setAllocatedSlot(int slotId, int zoneId);
    void setOccupiedTime(long long time);
    void setReleasedTime(long long time);
    
    bool canTransitionTo(RequestState newState) const;

private:
    int vehicleId;
    int requestedZone;
    long long requestTime;
    long long occupiedTime;
    long long releasedTime;
    RequestState currentState;
    bool penaltyFlag;
    int allocatedSlotId;
    int allocatedZoneId;
};

#endif
