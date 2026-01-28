#include "RollbackManager.h"

RollbackManager::RollbackManager()
    : top(-1), maxSize(MAX_ROLLBACK_STACK) {
    stack = new RollbackAction[MAX_ROLLBACK_STACK];
}

RollbackManager::~RollbackManager() {
    delete[] stack;
}

void RollbackManager::pushAction(const RollbackAction& action) {
    if (!isFull()) {
        stack[++top] = action;
    }
}

RollbackAction RollbackManager::popAction() {
    RollbackAction empty = {};
    if (isEmpty()) {
        return empty;
    }
    return stack[top--];
}

RollbackAction RollbackManager::peekAction() const {
    RollbackAction empty = {};
    if (isEmpty()) {
        return empty;
    }
    return stack[top];
}

bool RollbackManager::isEmpty() const {
    return top == -1;
}

bool RollbackManager::isFull() const {
    return top == maxSize - 1;
}

int RollbackManager::getStackSize() const {
    return top + 1;
}

int RollbackManager::rollbackLastK(int k) {
    int rolled = 0;
    for (int i = 0; i < k && !isEmpty(); ++i) {
        popAction();
        rolled++;
    }
    return rolled;
}
