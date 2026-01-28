#ifndef ZONE_H
#define ZONE_H

#include "ParkingArea.h"

class Zone {
public:
    static const int MAX_ZONES = 10;
    
    Zone(int zoneId, int numAreas, int slotsPerArea);
    ~Zone();
    
    int getZoneId() const;
    int getTotalCapacity() const;
    int getAvailableSlots() const;
    double getUtilizationRate() const;
    
    // Linked list of areas
    ParkingArea* getFirstArea() const;
    int getNumAreas() const;
    
    // Adjacency operations
    void addAdjacentZone(int zoneId);
    int* getAdjacentZones() const;
    int getNumAdjacentZones() const;
    
    // Allocation operations
    int findAvailableSlot();  // Returns area and slot info, -1 if none
    bool allocateSlot(int areaIndex, int slotIndex);
    bool releaseSlot(int areaIndex, int slotIndex);
    
    void display() const;

private:
    int zoneId;
    int numAreas;
    int slotsPerArea;
    ParkingArea* firstArea;  // Head of linked list
    
    // Adjacency matrix stored as array
    int adjacentZones[MAX_ZONES];
    int numAdjacentZones;
};

#endif
