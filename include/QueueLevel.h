#ifndef QUEUE_LEVEL_H
#define QUEUE_LEVEL_H

#include <deque>
#include <memory>
#include "Process.h"
#include "SchedulingPolicy.h"

/**
 * QueueLevel representa una de las colas del esquema MLQ.
 * Encapsula:
 *  - El nivel de prioridad de la cola respecto a las demás (menor
 *    número = mayor prioridad, la cola 1 se atiende antes que la 2, etc.)
 *  - La política de planificación asociada (RR, SJF, Priority, STCF)
 *  - Los procesos actualmente listos en esa cola
 */
class QueueLevel {
public:
    int levelId;                                  // Identificador de la cola (1, 2, 3...)
    std::unique_ptr<SchedulingPolicy> policy;      // Política asociada a esta cola
    std::deque<Process*> readyQueue;               // Procesos listos en esta cola

    QueueLevel(int levelId, std::unique_ptr<SchedulingPolicy> policy);

    bool empty() const;

    void addProcess(Process* p);

    // Selecciona (sin remover) el próximo proceso a ejecutar según la política
    Process* peekNext();

    // Remueve un proceso específico de la cola (cuando termina o agota su quantum)
    void remove(Process* p);
};

#endif // QUEUE_LEVEL_H
