#ifndef ROLLBACK_MANAGER_H
#define ROLLBACK_MANAGER_H

#include "ParkingRequest.h"

// Structure to store rollback information (Stack node)
struct RollbackOperation {
    int operationType;  // 0=Allocation, 1=Release, 2=StateChange
    ParkingRequest* request;
    int previousZone;
    int previousArea;
    int previousSlot;
    RequestState previousState;
};

class RollbackManager {
public:
    static const int MAX_ROLLBACK_HISTORY = 100;
    
    RollbackManager();
    ~RollbackManager();
    
    // Stack operations
    void push(int opType, ParkingRequest* req, 
              int pZone = -1, int pArea = -1, int pSlot = -1, 
              RequestState pState = REQUESTED);
    RollbackOperation* pop();
    RollbackOperation* peek() const;
    
    // Stack state
    bool isEmpty() const;
    bool isFull() const;
    int getSize() const;
    
    // Undo operations
    bool undoLastOperation();
    int undoLastN(int n);
    
    void display() const;
    void clear();

private:
    RollbackOperation** stack;
    int top;
    
    void applyRollback(RollbackOperation* op);
};

#endif
