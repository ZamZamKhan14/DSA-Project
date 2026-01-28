#include "ParkingSystem.h"
#include <iostream>
#include <cmath>

ParkingSystem::ParkingSystem(int numZones)
    : numZones(numZones), vehicleCount(0), requestCount(0) {
    zones = new Zone*[numZones];
    for (int i = 0; i < numZones; ++i) {
        zones[i] = nullptr;
    }
    
    vehicles = new Vehicle*[MAX_VEHICLES];
    for (int i = 0; i < MAX_VEHICLES; ++i) {
        vehicles[i] = nullptr;
    }
    
    requests = new ParkingRequest*[MAX_PARKING_REQUESTS];
    for (int i = 0; i < MAX_PARKING_REQUESTS; ++i) {
        requests[i] = nullptr;
    }
    
    engine = new AllocationEngine(numZones);
    rollbackMgr = new RollbackManager();
}

ParkingSystem::~ParkingSystem() {
    for (int i = 0; i < numZones; ++i) {
        if (zones[i] != nullptr) {
            delete zones[i];
        }
    }
    delete[] zones;
    
    for (int i = 0; i < MAX_VEHICLES; ++i) {
        if (vehicles[i] != nullptr) {
            delete vehicles[i];
        }
    }
    delete[] vehicles;
    
    for (int i = 0; i < MAX_PARKING_REQUESTS; ++i) {
        if (requests[i] != nullptr) {
            delete requests[i];
        }
    }
    delete[] requests;
    
    delete engine;
    delete rollbackMgr;
}

void ParkingSystem::setupZone(int zoneId, int numAreas, int slotsPerArea) {
    if (!isValidZoneId(zoneId)) return;
    
    Zone* zone = new Zone(zoneId);
    for (int i = 0; i < numAreas; ++i) {
        ParkingArea* area = new ParkingArea(i, zoneId, slotsPerArea);
        zone->addArea(area);
    }
    
    zones[zoneId] = zone;
    engine->addZone(zone);
}

void ParkingSystem::addZoneNeighbor(int zoneId, int neighborId) {
    if (isValidZoneId(zoneId) && isValidZoneId(neighborId) && zones[zoneId] != nullptr) {
        zones[zoneId]->addNeighbor(neighborId);
    }
}

bool ParkingSystem::registerVehicle(int vehicleId, int preferredZone) {
    if (!isValidZoneId(preferredZone) || vehicleCount >= MAX_VEHICLES) {
        return false;
    }
    
    Vehicle* vehicle = new Vehicle(vehicleId, preferredZone);
    vehicles[vehicleCount++] = vehicle;
    return true;
}

Vehicle* ParkingSystem::getVehicle(int vehicleId) {
    for (int i = 0; i < vehicleCount; ++i) {
        if (vehicles[i] != nullptr && vehicles[i]->getVehicleId() == vehicleId) {
            return vehicles[i];
        }
    }
    return nullptr;
}

bool ParkingSystem::requestParking(int vehicleId, int requestedZone, long long requestTime) {
    if (!isValidZoneId(requestedZone) || requestCount >= MAX_PARKING_REQUESTS) {
        return false;
    }
    
    ParkingRequest* request = new ParkingRequest(vehicleId, requestedZone, requestTime);
    requests[requestCount++] = request;
    
    // Automatically attempt allocation
    if (engine->allocateParking(request, zones)) {
        return true;
    }
    
    return false;
}

bool ParkingSystem::transitionRequest(int vehicleId, RequestState newState, long long timestamp) {
    ParkingRequest* request = getRequest(vehicleId);
    if (request == nullptr) {
        return false;
    }
    
    if (!request->canTransitionTo(newState)) {
        return false;
    }
    
    if (newState == RequestState::OCCUPIED) {
        request->setOccupiedTime(timestamp);
    } else if (newState == RequestState::RELEASED) {
        request->setReleasedTime(timestamp);
    }
    
    request->setState(newState);
    
    // Record rollback action
    RollbackAction action;
    action.vehicleId = vehicleId;
    action.slotId = request->getAllocatedSlotId();
    action.zoneId = request->getAllocatedZoneId();
    action.previousState = request->getState();
    rollbackMgr->pushAction(action);
    
    return true;
}

bool ParkingSystem::cancelParking(int vehicleId) {
    ParkingRequest* request = getRequest(vehicleId);
    if (request == nullptr) {
        return false;
    }
    
    if (engine->deallocateParking(request)) {
        return true;
    }
    
    return false;
}

ParkingRequest* ParkingSystem::getRequest(int vehicleId) {
    for (int i = 0; i < requestCount; ++i) {
        if (requests[i] != nullptr && requests[i]->getVehicleId() == vehicleId) {
            return requests[i];
        }
    }
    return nullptr;
}

int ParkingSystem::rollbackLastK(int k) {
    return rollbackMgr->rollbackLastK(k);
}

double ParkingSystem::getAverageParkingDuration() const {
    long long totalDuration = 0;
    int completedCount = 0;
    
    for (int i = 0; i < requestCount; ++i) {
        if (requests[i] != nullptr && requests[i]->getState() == RequestState::RELEASED) {
            long long duration = requests[i]->getReleasedTime() - requests[i]->getOccupiedTime();
            totalDuration += duration;
            completedCount++;
        }
    }
    
    if (completedCount == 0) return 0.0;
    return (double)totalDuration / completedCount;
}

double ParkingSystem::getZoneUtilizationRate(int zoneId) const {
    if (!isValidZoneId(zoneId) || zones[zoneId] == nullptr) {
        return 0.0;
    }
    
    Zone* zone = zones[zoneId];
    int totalSlots = zone->getTotalSlots();
    int availableSlots = zone->getTotalAvailableSlots();
    
    if (totalSlots == 0) return 0.0;
    return (double)(totalSlots - availableSlots) / totalSlots;
}

int ParkingSystem::getCancelledRequestCount() const {
    int count = 0;
    for (int i = 0; i < requestCount; ++i) {
        if (requests[i] != nullptr && requests[i]->getState() == RequestState::CANCELLED) {
            count++;
        }
    }
    return count;
}

int ParkingSystem::getCompletedRequestCount() const {
    int count = 0;
    for (int i = 0; i < requestCount; ++i) {
        if (requests[i] != nullptr && requests[i]->getState() == RequestState::RELEASED) {
            count++;
        }
    }
    return count;
}

int ParkingSystem::getPeakUsageZone() const {
    int peakZone = -1;
    double maxUtilization = 0.0;
    
    for (int i = 0; i < numZones; ++i) {
        if (zones[i] != nullptr) {
            double utilization = getZoneUtilizationRate(i);
            if (utilization > maxUtilization) {
                maxUtilization = utilization;
                peakZone = i;
            }
        }
    }
    
    return peakZone;
}

void ParkingSystem::printSystemStatus() const {
    std::cout << "\n=== PARKING SYSTEM STATUS ===" << std::endl;
    std::cout << "Total Requests: " << requestCount << std::endl;
    std::cout << "Completed Requests: " << getCompletedRequestCount() << std::endl;
    std::cout << "Cancelled Requests: " << getCancelledRequestCount() << std::endl;
    std::cout << "Average Parking Duration: " << getAverageParkingDuration() << " units" << std::endl;
    
    std::cout << "\nZone Utilization:" << std::endl;
    for (int i = 0; i < numZones; ++i) {
        if (zones[i] != nullptr) {
            double util = getZoneUtilizationRate(i);
            std::cout << "  Zone " << i << ": " << (util * 100) << "%" << std::endl;
        }
    }
    
    std::cout << "Peak Usage Zone: " << getPeakUsageZone() << std::endl;
    std::cout << "Rollback Stack Size: " << rollbackMgr->getStackSize() << std::endl;
    std::cout << "============================\n" << std::endl;
}

bool ParkingSystem::isValidZoneId(int zoneId) const {
    return zoneId >= 0 && zoneId < numZones;
}

bool ParkingSystem::isValidVehicleId(int vehicleId) const {
    return vehicleId >= 0;
}
