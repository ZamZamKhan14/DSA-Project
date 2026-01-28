#ifndef PARKING_SLOT_H
#define PARKING_SLOT_H

class ParkingSlot {
public:
    ParkingSlot(int slotId, int zoneId);
    
    int getSlotId() const;
    int getZoneId() const;
    bool isAvailable() const;
    
    void setAvailable(bool available);
    void setZoneId(int zoneId);

private:
    int slotId;
    int zoneId;
    bool available;
};

#endif
