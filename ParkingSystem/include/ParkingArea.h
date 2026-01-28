#ifndef PARKING_AREA_H
#define PARKING_AREA_H

#include "ParkingSlot.h"

// Linked list node structure for parking areas
class ParkingArea {
public:
    static const int MAX_SLOTS_PER_AREA = 10;
    
    ParkingArea(int areaId, int zoneId, int capacity);
    ~ParkingArea();
    
    // Linked list operations
    ParkingArea* getNext() const;
    void setNext(ParkingArea* next);
    
    // Area information
    int getAreaId() const;
    int getZoneId() const;
    int getCapacity() const;
    int getAvailableCount() const;
    
    // Slot operations
    int findAvailableSlot();  // Returns slot index or -1
    ParkingSlot* getSlot(int slotIndex);
    bool allocateSlot(int slotIndex);
    bool releaseSlot(int slotIndex);
    
    void display() const;

private:
    int areaId;
    int zoneId;
    int capacity;
    ParkingSlot** slots;  // Array of slot pointers
    ParkingArea* next;    // Linked list pointer
};

#endif
