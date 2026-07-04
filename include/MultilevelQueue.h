#ifndef MULTILEVEL_QUEUE_H
#define MULTILEVEL_QUEUE_H

#include <vector>
#include <memory>
#include "Process.h"
#include "QueueLevel.h"

/**
 * MultilevelQueue
 * Clase principal del simulador. Administra varias colas (QueueLevel),
 * cada una con su propia política de planificación, y las colas de
 * mayor prioridad (menor levelId) siempre expropian a las de menor
 * prioridad: si llega o queda listo un proceso en una cola de mayor
 * prioridad, la CPU se le asigna a esa cola inmediatamente.
 *
 * El algoritmo simula el tiempo mediante eventos discretos: en cada
 * paso se determina cuál es el próximo proceso a ejecutar (recorriendo
 * las colas de mayor a menor prioridad) y por cuánto tiempo, avanzando
 * el reloj de simulación en consecuencia.
 */
class MultilevelQueue {
public:
    MultilevelQueue();

    // Agrega una cola con su política. El orden de inserción define
    // la prioridad entre colas (la primera insertada es la de mayor
    // prioridad).
    void addQueueLevel(int levelId, std::unique_ptr<SchedulingPolicy> policy);

    // Carga la lista de procesos a simular (no inicia la simulación).
    //
    // IMPORTANTE: el planificador guarda punteros (Process*) hacia los
    // elementos de `processes`, no copias. Por lo tanto, el vector
    // `processes` debe permanecer sin cambios de tamaño (sin push_back,
    // emplace_back, resize, etc.) durante toda la vida de este
    // MultilevelQueue, ya que cualquier reasignación interna de un
    // std::vector invalidaría dichos punteros. En este proyecto el
    // vector se construye completo en FileParser::parse() antes de
    // llamar a loadProcesses(), por lo que esta precondición siempre
    // se cumple.
    void loadProcesses(std::vector<Process>& processes);

    // Ejecuta la simulación completa. Al terminar, cada Process en
    // `processes` tiene sus métricas (WT, CT, RT, TAT) calculadas.
    void run();

    // Devuelve los procesos en el orden en que terminaron su ejecución,
    // útil para generar el reporte de salida.
    const std::vector<Process*>& getFinishOrder() const { return finishOrder; }

private:
    std::vector<QueueLevel> levels;      // Colas ordenadas por prioridad
    std::vector<Process*> allProcesses;  // Punteros a todos los procesos
    std::vector<Process*> finishOrder;   // Orden de finalización
    double currentTime;

    // Mueve a las colas correspondientes los procesos cuyo AT <= currentTime
    void admitArrivals(double uptoTime);

    // Devuelve un puntero a la cola de mayor prioridad que tenga procesos listos
    QueueLevel* highestPriorityNonEmptyQueue();

    // Determina el siguiente instante de llegada de un proceso aún no admitido
    double nextArrivalTime() const;

    bool allFinished() const;
};

#endif // MULTILEVEL_QUEUE_H
