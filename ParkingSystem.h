#ifndef PARKING_SYSTEM_H
#define PARKING_SYSTEM_H

#include "Zone.h"
#include "Vehicle.h"
#include "ParkingRequest.h"
#include "AllocationEngine.h"
#include "RollbackManager.h"

const int MAX_VEHICLES = 500;
const int MAX_PARKING_REQUESTS = 1000;

class ParkingSystem {
public:
    ParkingSystem(int numZones);
    ~ParkingSystem();
    
    // Zone management
    void setupZone(int zoneId, int numAreas, int slotsPerArea);
    void addZoneNeighbor(int zoneId, int neighborId);
    
    // Vehicle management
    bool registerVehicle(int vehicleId, int preferredZone);
    Vehicle* getVehicle(int vehicleId);
    
    // Parking request management
    bool requestParking(int vehicleId, int requestedZone, long long requestTime);
    bool transitionRequest(int vehicleId, RequestState newState, long long timestamp = 0);
    bool cancelParking(int vehicleId);
    ParkingRequest* getRequest(int vehicleId);
    
    // Rollback operations
    int rollbackLastK(int k);
    
    // Analytics
    double getAverageParkingDuration() const;
    double getZoneUtilizationRate(int zoneId) const;
    int getCancelledRequestCount() const;
    int getCompletedRequestCount() const;
    int getPeakUsageZone() const;
    
    // Utility
    void printSystemStatus() const;

private:
    Zone** zones;
    int numZones;
    
    Vehicle** vehicles;
    int vehicleCount;
    
    ParkingRequest** requests;
    int requestCount;
    
    AllocationEngine* engine;
    RollbackManager* rollbackMgr;
    
    // Helper methods
    bool isValidZoneId(int zoneId) const;
    bool isValidVehicleId(int vehicleId) const;
};

#endif
