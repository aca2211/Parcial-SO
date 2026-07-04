#ifndef PROCESS_H
#define PROCESS_H

#include <string>

/**
 * Clase Process
 * Representa un proceso a planificar. Contiene tanto los datos
 * "de entrada" (etiqueta, BT, AT, Q, Prioridad) como el estado
 * mutable que usa el planificador durante la simulación
 * (tiempo restante, primera vez que se ejecuta, etc.) y las
 * métricas finales (WT, CT, RT, TAT).
 */
class Process {
public:
    // --- Datos de entrada ---
    std::string label;   // Etiqueta del proceso (p1, A, proc1, ...)
    double burstTime;    // Tiempo total de CPU requerido
    double arrivalTime;  // Tiempo de llegada al sistema
    int queue;           // Cola a la que pertenece (1, 2, 3, ...)
    int priority;        // Prioridad dentro de su cola (5 = más alta)

    // --- Estado interno de simulación ---
    double remainingTime;   // Tiempo de CPU restante
    bool started;            // ¿Ya tuvo su primera ejecución?
    double lastExecEnd;      // Último instante en que dejó la CPU (para WT incremental)

    // --- Métricas de salida ---
    double waitingTime;      // WT
    double completionTime;   // CT
    double responseTime;     // RT
    double turnaroundTime;   // TAT

    Process(std::string label, double burstTime, double arrivalTime,
            int queue, int priority);

    // Indica si el proceso ya terminó su ejecución
    bool isFinished() const;

    // Calcula TAT y WT finales una vez el proceso termina
    void finish(double currentTime);
};

#endif // PROCESS_H
