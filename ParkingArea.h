#ifndef PARKING_AREA_H
#define PARKING_AREA_H

#include "ParkingSlot.h"

const int MAX_SLOTS_PER_AREA = 50;

// Linked list node for ParkingArea
class ParkingArea {
public:
    ParkingArea(int areaId, int zoneId, int numSlots);
    ~ParkingArea();
    
    int getAreaId() const;
    int getZoneId() const;
    int getNumSlots() const;
    int getAvailableCount() const;
    
    ParkingSlot* getSlot(int slotIndex);
    ParkingSlot* findAvailableSlot();
    
    ParkingArea* getNext() const;
    void setNext(ParkingArea* next);

private:
    int areaId;
    int zoneId;
    ParkingSlot** slots;  // Array of pointers to ParkingSlot
    int numSlots;
    ParkingArea* next;    // Linked list pointer
};

#endif
