#include "QueueLevel.h"
#include <algorithm>

QueueLevel::QueueLevel(int levelId, std::unique_ptr<SchedulingPolicy> policy)
    : levelId(levelId), policy(std::move(policy)) {}

bool QueueLevel::empty() const {
    return readyQueue.empty();
}

void QueueLevel::addProcess(Process* p) {
    readyQueue.push_back(p);
}

Process* QueueLevel::peekNext() {
    int idx = policy->selectNext(readyQueue);
    if (idx < 0) return nullptr;
    return readyQueue[idx];
}

void QueueLevel::remove(Process* p) {
    readyQueue.erase(
        std::remove(readyQueue.begin(), readyQueue.end(), p),
        readyQueue.end());
}
