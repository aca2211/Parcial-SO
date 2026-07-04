#ifndef SCHEDULING_POLICY_H
#define SCHEDULING_POLICY_H

#include <vector>
#include <deque>
#include "Process.h"

/**
 * Clase base abstracta para las políticas de planificación de una cola.
 * Cada cola del MLQ tiene asociada una política (RR, SJF, STCF, Priority)
 * que decide, dado el conjunto de procesos listos en esa cola, cuál se
 * ejecuta a continuación y por cuánto tiempo (quantum).
 *
 * Se usa el patrón "Strategy": el MultilevelQueue delega en la política
 * de cada cola la decisión de selección, sin conocer los detalles de
 * cada algoritmo.
 */
class SchedulingPolicy {
public:
    virtual ~SchedulingPolicy() = default;

    // Nombre de la política, útil para logs/depuración
    virtual std::string name() const = 0;

    // ¿Es una política expropiativa dentro de su propia cola?
    // (RR y STCF sí; SJF y Priority en este diseño se ejecutan
    //  a no-expropiativas dentro de su propia cola)
    virtual bool isPreemptive() const = 0;

    /**
     * Selecciona el índice (dentro de readyQueue) del proceso que debe
     * ejecutarse a continuación. Devuelve -1 si la cola está vacía.
     */
    virtual int selectNext(const std::deque<Process*>& readyQueue) = 0;

    /**
     * Devuelve la porción de tiempo (quantum) que el proceso seleccionado
     * puede ejecutar antes de ser reevaluado. Para políticas no basadas
     * en tiempo (SJF, Priority, STCF) se retorna el remainingTime completo,
     * ya que corren hasta terminar o hasta ser expropiadas por otra cola.
     */
    virtual double timeSlice(const Process* p) const = 0;
};

#endif // SCHEDULING_POLICY_H
