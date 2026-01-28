#include "../include/ParkingSystem.h"
#include <iostream>

ParkingSystem::ParkingSystem(int numZones, int slotsPerZone)
    : numZones(numZones), slotsPerZone(slotsPerZone), vehicleCount(0), requestCount(0) {
    
    // Initialize zones
    zones = new Zone*[numZones];
    for (int i = 0; i < numZones; i++) {
        zones[i] = new Zone(i, 2, slotsPerZone);  // 2 areas per zone
    }
    
    // Setup adjacency for zones
    for (int i = 0; i < numZones; i++) {
        if (i > 0) zones[i]->addAdjacentZone(i - 1);
        if (i < numZones - 1) zones[i]->addAdjacentZone(i + 1);
    }
    
    // Initialize vehicle registry
    vehicles = new Vehicle*[MAX_VEHICLES];
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i] = nullptr;
    }
    
    // Initialize request queue
    requests = new ParkingRequest*[MAX_REQUESTS];
    for (int i = 0; i < MAX_REQUESTS; i++) {
        requests[i] = nullptr;
    }
    
    // Initialize engine and rollback manager
    engine = new AllocationEngine(zones, numZones);
    rollbackManager = new RollbackManager();
}

ParkingSystem::~ParkingSystem() {
    // Clean up zones
    for (int i = 0; i < numZones; i++) {
        delete zones[i];
    }
    delete[] zones;
    
    // Clean up vehicles
    for (int i = 0; i < vehicleCount; i++) {
        delete vehicles[i];
    }
    delete[] vehicles;
    
    // Clean up requests
    for (int i = 0; i < requestCount; i++) {
        delete requests[i];
    }
    delete[] requests;
    
    delete engine;
    delete rollbackManager;
}

bool ParkingSystem::registerVehicle(const char* licensePlate, int preferredZone) {
    if (vehicleCount >= MAX_VEHICLES) return false;
    if (preferredZone < 0 || preferredZone >= numZones) return false;
    
    // Check if vehicle already registered
    if (getVehicleIndex(licensePlate) != -1) return false;
    
    vehicles[vehicleCount] = new Vehicle(licensePlate, preferredZone);
    vehicleCount++;
    return true;
}

Vehicle* ParkingSystem::getVehicle(const char* licensePlate) const {
    int index = getVehicleIndex(licensePlate);
    return index != -1 ? vehicles[index] : nullptr;
}

bool ParkingSystem::requestParking(const char* licensePlate) {
    if (requestCount >= MAX_REQUESTS) return false;
    
    Vehicle* vehicle = getVehicle(licensePlate);
    if (vehicle == nullptr) return false;
    
    // Check if request already exists
    if (getRequestIndex(licensePlate) != -1) return false;
    
    ParkingRequest* request = new ParkingRequest(licensePlate, vehicle->getPreferredZone());
    
    if (engine->allocateParking(request)) {
        requests[requestCount] = request;
        requestCount++;
        return true;
    }
    
    delete request;
    return false;
}

bool ParkingSystem::occupySlot(const char* licensePlate) {
    ParkingRequest* request = findRequest(licensePlate);
    if (request == nullptr) return false;
    return request->transitionToOccupied();
}

bool ParkingSystem::releaseSlot(const char* licensePlate) {
    ParkingRequest* request = findRequest(licensePlate);
    if (request == nullptr) return false;
    
    if (engine->releaseParkingSlot(request)) {
        return request->transitionToReleased();
    }
    return false;
}

bool ParkingSystem::cancelRequest(const char* licensePlate) {
    ParkingRequest* request = findRequest(licensePlate);
    if (request == nullptr) return false;
    
    if (request->transitionToCancelled()) {
        if (request->getState() != REQUESTED) {
            engine->releaseParkingSlot(request);
        }
        return true;
    }
    return false;
}

ParkingRequest* ParkingSystem::findRequest(const char* licensePlate) const {
    int index = getRequestIndex(licensePlate);
    return index != -1 ? requests[index] : nullptr;
}

void ParkingSystem::displayRequestStatus(const char* licensePlate) const {
    ParkingRequest* request = findRequest(licensePlate);
    if (request != nullptr) {
        request->display();
    } else {
        std::cout << "Request not found for vehicle: " << licensePlate << "\n";
    }
}

int ParkingSystem::getTotalVehicles() const {
    return vehicleCount;
}

int ParkingSystem::getTotalRequests() const {
    return requestCount;
}

int ParkingSystem::getCompletedRequests() const {
    int count = 0;
    for (int i = 0; i < requestCount; i++) {
        if (requests[i]->getState() == RELEASED) count++;
    }
    return count;
}

int ParkingSystem::getCancelledRequests() const {
    int count = 0;
    for (int i = 0; i < requestCount; i++) {
        if (requests[i]->getState() == CANCELLED) count++;
    }
    return count;
}

int ParkingSystem::getPendingRequests() const {
    int count = 0;
    for (int i = 0; i < requestCount; i++) {
        if (requests[i]->getState() == REQUESTED || requests[i]->getState() == ALLOCATED) count++;
    }
    return count;
}

double ParkingSystem::getSystemUtilization() const {
    return engine->getSystemUtilization();
}

int ParkingSystem::getMostUtilizedZone() const {
    int maxZone = 0;
    int maxUtil = 0;
    for (int i = 0; i < numZones; i++) {
        int util = engine->getZoneUtilization(i);
        if (util > maxUtil) {
            maxUtil = util;
            maxZone = i;
        }
    }
    return maxZone;
}

int ParkingSystem::getLeastUtilizedZone() const {
    int minZone = 0;
    int minUtil = 101;
    for (int i = 0; i < numZones; i++) {
        int util = engine->getZoneUtilization(i);
        if (util < minUtil) {
            minUtil = util;
            minZone = i;
        }
    }
    return minZone;
}

bool ParkingSystem::undoLastAllocation() {
    return rollbackManager->undoLastOperation();
}

int ParkingSystem::undoLastNAllocations(int n) {
    return rollbackManager->undoLastN(n);
}

void ParkingSystem::displaySystemStatus() const {
    std::cout << "\n========== PARKING SYSTEM STATUS ==========\n";
    std::cout << "Total Zones: " << numZones << "\n";
    std::cout << "Total Vehicles: " << getTotalVehicles() << "\n";
    std::cout << "Total Requests: " << getTotalRequests() << "\n";
    std::cout << "Completed: " << getCompletedRequests() << "\n";
    std::cout << "Cancelled: " << getCancelledRequests() << "\n";
    std::cout << "Pending: " << getPendingRequests() << "\n";
    std::cout << "System Utilization: " << (int)(getSystemUtilization() * 100) << "%\n";
    std::cout << "Most Utilized Zone: " << getMostUtilizedZone() << "\n";
    std::cout << "Least Utilized Zone: " << getLeastUtilizedZone() << "\n";
    std::cout << "==========================================\n\n";
}

void ParkingSystem::displayAllZones() const {
    std::cout << "\n========== ALL ZONES ==========\n";
    for (int i = 0; i < numZones; i++) {
        zones[i]->display();
    }
    std::cout << "===============================\n\n";
}

void ParkingSystem::displayAllRequests() const {
    std::cout << "\n========== ALL REQUESTS ==========\n";
    for (int i = 0; i < requestCount; i++) {
        requests[i]->display();
    }
    std::cout << "==================================\n\n";
}

void ParkingSystem::generateReport() const {
    std::cout << "\n========== SYSTEM REPORT ==========\n";
    displaySystemStatus();
    displayAllZones();
    displayAllRequests();
    std::cout << "===================================\n\n";
}

int ParkingSystem::getVehicleIndex(const char* licensePlate) const {
    for (int i = 0; i < vehicleCount; i++) {
        if (strcmp(vehicles[i]->getLicensePlate(), licensePlate) == 0) {
            return i;
        }
    }
    return -1;
}

int ParkingSystem::getRequestIndex(const char* licensePlate) const {
    for (int i = 0; i < requestCount; i++) {
        if (strcmp(requests[i]->getVehicleId(), licensePlate) == 0) {
            return i;
        }
    }
    return -1;
}
