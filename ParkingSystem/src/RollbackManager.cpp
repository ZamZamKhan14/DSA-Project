#include "../include/RollbackManager.h"
#include <iostream>

RollbackManager::RollbackManager() : top(-1) {
    stack = new RollbackOperation*[MAX_ROLLBACK_HISTORY];
    for (int i = 0; i < MAX_ROLLBACK_HISTORY; i++) {
        stack[i] = nullptr;
    }
}

RollbackManager::~RollbackManager() {
    for (int i = 0; i <= top; i++) {
        delete stack[i];
    }
    delete[] stack;
}

void RollbackManager::push(int opType, ParkingRequest* req, int pZone, int pArea, int pSlot, RequestState pState) {
    if (isFull()) return;
    
    top++;
    stack[top] = new RollbackOperation();
    stack[top]->operationType = opType;
    stack[top]->request = req;
    stack[top]->previousZone = pZone;
    stack[top]->previousArea = pArea;
    stack[top]->previousSlot = pSlot;
    stack[top]->previousState = pState;
}

RollbackOperation* RollbackManager::pop() {
    if (isEmpty()) return nullptr;
    
    RollbackOperation* op = stack[top];
    stack[top] = nullptr;
    top--;
    return op;
}

RollbackOperation* RollbackManager::peek() const {
    if (isEmpty()) return nullptr;
    return stack[top];
}

bool RollbackManager::isEmpty() const {
    return top == -1;
}

bool RollbackManager::isFull() const {
    return top >= MAX_ROLLBACK_HISTORY - 1;
}

int RollbackManager::getSize() const {
    return top + 1;
}

bool RollbackManager::undoLastOperation() {
    if (isEmpty()) return false;
    
    RollbackOperation* op = pop();
    applyRollback(op);
    delete op;
    return true;
}

int RollbackManager::undoLastN(int n) {
    int undone = 0;
    for (int i = 0; i < n && !isEmpty(); i++) {
        if (undoLastOperation()) {
            undone++;
        }
    }
    return undone;
}

void RollbackManager::applyRollback(RollbackOperation* op) {
    if (op == nullptr || op->request == nullptr) return;
    
    // Restore previous state
    // This is simplified - full implementation would restore slot states too
    std::cout << "Rolled back operation for: " << op->request->getVehicleId() << "\n";
}

void RollbackManager::display() const {
    std::cout << "\n=== Rollback History ===\n";
    std::cout << "Stack size: " << getSize() << "\n";
    std::cout << "Max capacity: " << MAX_ROLLBACK_HISTORY << "\n";
    std::cout << "========================\n\n";
}

void RollbackManager::clear() {
    for (int i = 0; i <= top; i++) {
        delete stack[i];
        stack[i] = nullptr;
    }
    top = -1;
}
