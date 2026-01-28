#ifndef PARKING_SYSTEM_H
#define PARKING_SYSTEM_H

#include "Zone.h"
#include "Vehicle.h"
#include "ParkingRequest.h"
#include "AllocationEngine.h"
#include "RollbackManager.h"

class ParkingSystem {
public:
    static const int MAX_VEHICLES = 1000;
    static const int MAX_REQUESTS = 5000;
    
    ParkingSystem(int numZones, int slotsPerZone);
    ~ParkingSystem();
    
    // Vehicle management
    bool registerVehicle(const char* licensePlate, int preferredZone);
    Vehicle* getVehicle(const char* licensePlate) const;
    
    // Parking requests
    bool requestParking(const char* licensePlate);
    bool occupySlot(const char* licensePlate);
    bool releaseSlot(const char* licensePlate);
    bool cancelRequest(const char* licensePlate);
    
    // Request management
    ParkingRequest* findRequest(const char* licensePlate) const;
    void displayRequestStatus(const char* licensePlate) const;
    
    // Analytics
    int getTotalVehicles() const;
    int getTotalRequests() const;
    int getCompletedRequests() const;
    int getCancelledRequests() const;
    int getPendingRequests() const;
    
    double getSystemUtilization() const;
    int getMostUtilizedZone() const;
    int getLeastUtilizedZone() const;
    
    // Rollback operations
    bool undoLastAllocation();
    int undoLastNAllocations(int n);
    
    // Display and reporting
    void displaySystemStatus() const;
    void displayAllZones() const;
    void displayAllRequests() const;
    void generateReport() const;

private:
    Zone** zones;
    int numZones;
    int slotsPerZone;
    
    // Vehicle registry
    Vehicle** vehicles;
    int vehicleCount;
    
    // Request queue (array-based)
    ParkingRequest** requests;
    int requestCount;
    
    // Allocation and rollback
    AllocationEngine* engine;
    RollbackManager* rollbackManager;
    
    // Helper methods
    int getVehicleIndex(const char* licensePlate) const;
    int getRequestIndex(const char* licensePlate) const;
};

#endif
