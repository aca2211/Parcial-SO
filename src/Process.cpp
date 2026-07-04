#include "Process.h"

Process::Process(std::string label, double burstTime, double arrivalTime,
                  int queue, int priority)
    : label(std::move(label)),
      burstTime(burstTime),
      arrivalTime(arrivalTime),
      queue(queue),
      priority(priority),
      remainingTime(burstTime),
      started(false),
      lastExecEnd(arrivalTime),
      waitingTime(0),
      completionTime(0),
      responseTime(0),
      turnaroundTime(0) {}

bool Process::isFinished() const {
    return remainingTime <= 0.0;
}

void Process::finish(double currentTime) {
    completionTime = currentTime;
    turnaroundTime = completionTime - arrivalTime;
    waitingTime = turnaroundTime - burstTime;
}
