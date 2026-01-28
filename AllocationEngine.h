#ifndef ALLOCATION_ENGINE_H
#define ALLOCATION_ENGINE_H

#include "Zone.h"
#include "ParkingRequest.h"

const int MAX_REQUESTS = 1000;
const int MAX_ALLOCATION_RECORDS = 1000;

// Allocation record for tracking decisions
struct AllocationRecord {
    int vehicleId;
    int slotId;
    int allocatedZoneId;
    int requestedZoneId;
    bool wasPenalized;
    int previousSlotState;  // 0 = was available, 1 = was occupied
};

class AllocationEngine {
public:
    AllocationEngine(int maxZones);
    ~AllocationEngine();
    
    void addZone(Zone* zone);
    Zone* getZone(int zoneId);
    
    // Core allocation logic
    bool allocateParking(ParkingRequest* request, Zone** zones);
    bool deallocateParking(ParkingRequest* request);
    
    // Allocation record tracking
    void recordAllocation(const AllocationRecord& record);
    int getAllocationCount() const;
    AllocationRecord* getAllocationRecords();

private:
    Zone** zones;
    int maxZones;
    
    AllocationRecord* records;
    int recordCount;
    
    // Helper methods
    ParkingSlot* findSlotInZone(Zone* zone);
    ParkingSlot* findSlotInAdjacentZones(int requestedZoneId, Zone** allZones, bool& foundPenalty);
};

#endif
