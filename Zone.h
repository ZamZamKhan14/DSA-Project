#ifndef ZONE_H
#define ZONE_H

#include "ParkingArea.h"

const int MAX_ZONES = 10;
const int MAX_AREAS_PER_ZONE = 20;

class Zone {
public:
    Zone(int zoneId);
    ~Zone();
    
    int getZoneId() const;
    
    // Area management (using linked list)
    void addArea(ParkingArea* area);
    ParkingArea* getFirstArea() const;
    int getAreaCount() const;
    int getTotalAvailableSlots() const;
    int getTotalSlots() const;
    
    // Adjacency list for neighboring zones (using array)
    void addNeighbor(int neighborZoneId);
    int* getNeighbors() const;
    int getNeighborCount() const;

private:
    int zoneId;
    ParkingArea* areaListHead;  // Linked list of areas
    int areaCount;
    
    int neighbors[MAX_ZONES];   // Array of neighbor zone IDs
    int neighborCount;
};

#endif
