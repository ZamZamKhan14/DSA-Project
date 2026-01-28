#ifndef ALLOCATION_ENGINE_H
#define ALLOCATION_ENGINE_H

#include "Zone.h"
#include "ParkingRequest.h"

class AllocationEngine {
public:
    AllocationEngine(Zone** zones, int numZones);
    ~AllocationEngine();
    
    // Main allocation logic
    bool allocateParking(ParkingRequest* request);
    bool releaseParkingSlot(ParkingRequest* request);
    
    // Helper methods
    int findAvailableSlotInZone(int zoneId);
    int findAvailableSlotInAdjacentZones(int zoneId);
    
    // Analytics
    int getZoneUtilization(int zoneId) const;
    int getTotalAvailableSlots() const;
    int getTotalOccupiedSlots() const;
    double getSystemUtilization() const;
    
    void displayAllocationStatus() const;

private:
    Zone** zones;
    int numZones;
    
    // Helper for allocation logic
    bool allocateToZone(ParkingRequest* request, int targetZone, bool crossZonePenalty);
};

#endif
