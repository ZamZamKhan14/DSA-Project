#ifndef ROLLBACK_MANAGER_H
#define ROLLBACK_MANAGER_H

#include "ParkingRequest.h"

const int MAX_ROLLBACK_STACK = 500;

// Stack node for rollback operations
struct RollbackAction {
    int vehicleId;
    int slotId;
    int zoneId;
    RequestState previousState;
};

class RollbackManager {
public:
    RollbackManager();
    ~RollbackManager();
    
    // Stack-based rollback operations
    void pushAction(const RollbackAction& action);
    RollbackAction popAction();
    RollbackAction peekAction() const;
    bool isEmpty() const;
    bool isFull() const;
    int getStackSize() const;
    
    // Rollback last K operations
    int rollbackLastK(int k);

private:
    RollbackAction* stack;
    int top;
    int maxSize;
};

#endif
