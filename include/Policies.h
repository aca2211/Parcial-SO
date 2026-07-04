#ifndef POLICIES_H
#define POLICIES_H

#include "SchedulingPolicy.h"
#include <algorithm>
#include <limits>

/**
 * Round Robin con quantum configurable.
 * Selecciona siempre el primero de la cola (FIFO) y le asigna
 * como máximo `quantum` unidades de tiempo.
 */
class RoundRobinPolicy : public SchedulingPolicy {
public:
    explicit RoundRobinPolicy(double quantum) : quantum(quantum) {}

    std::string name() const override {
        return "RR(" + std::to_string((int)quantum) + ")";
    }

    bool isPreemptive() const override { return true; }

    int selectNext(const std::deque<Process*>& readyQueue) override {
        if (readyQueue.empty()) return -1;
        return 0; // el primero en la cola (FIFO)
    }

    double timeSlice(const Process* p) const override {
        return std::min(quantum, p->remainingTime);
    }

private:
    double quantum;
};

/**
 * Shortest Job First (no expropiativo).
 * Selecciona el proceso con menor burstTime original. Una vez
 * seleccionado, corre hasta terminar (o hasta ser expropiado
 * por una cola de mayor prioridad en el MLQ).
 */
class SJFPolicy : public SchedulingPolicy {
public:
    std::string name() const override { return "SJF"; }
    bool isPreemptive() const override { return false; }

    int selectNext(const std::deque<Process*>& readyQueue) override {
        if (readyQueue.empty()) return -1;
        int best = 0;
        for (size_t i = 1; i < readyQueue.size(); ++i) {
            if (readyQueue[i]->burstTime < readyQueue[best]->burstTime) {
                best = static_cast<int>(i);
            }
        }
        return best;
    }

    double timeSlice(const Process* p) const override {
        return p->remainingTime; // corre completo
    }
};

/**
 * Shortest Time-to-Completion First (expropiativo).
 * Selecciona el proceso con menor tiempo restante. Al ser
 * expropiativo, el time-slice retornado es pequeño (1 unidad)
 * para forzar reevaluación constante frente a nuevas llegadas.
 */
class STCFPolicy : public SchedulingPolicy {
public:
    std::string name() const override { return "STCF"; }
    bool isPreemptive() const override { return true; }

    int selectNext(const std::deque<Process*>& readyQueue) override {
        if (readyQueue.empty()) return -1;
        int best = 0;
        for (size_t i = 1; i < readyQueue.size(); ++i) {
            if (readyQueue[i]->remainingTime < readyQueue[best]->remainingTime) {
                best = static_cast<int>(i);
            }
        }
        return best;
    }

    double timeSlice(const Process* p) const override {
        // Se ejecuta de a 1 unidad de tiempo para poder reevaluar
        // si llega un proceso más corto.
        return std::min(1.0, p->remainingTime);
    }
};

/**
 * Priority Scheduling (no expropiativo dentro de la cola).
 * Selecciona el proceso con mayor prioridad (5 = más alta).
 * En caso de empate, se respeta el orden de llegada (FIFO).
 */
class PriorityPolicy : public SchedulingPolicy {
public:
    std::string name() const override { return "Priority"; }
    bool isPreemptive() const override { return false; }

    int selectNext(const std::deque<Process*>& readyQueue) override {
        if (readyQueue.empty()) return -1;
        int best = 0;
        for (size_t i = 1; i < readyQueue.size(); ++i) {
            if (readyQueue[i]->priority > readyQueue[best]->priority) {
                best = static_cast<int>(i);
            }
        }
        return best;
    }

    double timeSlice(const Process* p) const override {
        return p->remainingTime; // corre completo
    }
};

#endif // POLICIES_H
