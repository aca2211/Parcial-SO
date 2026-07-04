#include "MultilevelQueue.h"
#include <algorithm>
#include <limits>

MultilevelQueue::MultilevelQueue() : currentTime(0.0) {}

void MultilevelQueue::addQueueLevel(int levelId, std::unique_ptr<SchedulingPolicy> policy) {
    levels.emplace_back(levelId, std::move(policy));
}

void MultilevelQueue::loadProcesses(std::vector<Process>& processes) {
    allProcesses.clear();
    finishOrder.clear();
    for (auto& p : processes) {
        allProcesses.push_back(&p);
    }
    // Orden inicial por tiempo de llegada, para admitir en el orden correcto
    std::sort(allProcesses.begin(), allProcesses.end(),
              [](Process* a, Process* b) { return a->arrivalTime < b->arrivalTime; });
    currentTime = 0.0;
}

void MultilevelQueue::admitArrivals(double uptoTime) {
    for (Process* p : allProcesses) {
        if (p->arrivalTime <= uptoTime && !p->isFinished() &&
            p->remainingTime == p->burstTime /* aún no admitido */) {
            // Buscamos la cola cuyo levelId coincide con p->queue
            for (auto& lvl : levels) {
                if (lvl.levelId == p->queue) {
                    // Evitar re-admitir si ya está en la cola
                    bool already = std::find(lvl.readyQueue.begin(), lvl.readyQueue.end(), p)
                                    != lvl.readyQueue.end();
                    if (!already) {
                        lvl.addProcess(p);
                    }
                    break;
                }
            }
        }
    }
}

QueueLevel* MultilevelQueue::highestPriorityNonEmptyQueue() {
    for (auto& lvl : levels) {
        if (!lvl.empty()) return &lvl;
    }
    return nullptr;
}

double MultilevelQueue::nextArrivalTime() const {
    double best = std::numeric_limits<double>::infinity();
    for (Process* p : allProcesses) {
        if (!p->isFinished() && p->remainingTime == p->burstTime && p->arrivalTime > currentTime) {
            best = std::min(best, p->arrivalTime);
        }
    }
    return best;
}

bool MultilevelQueue::allFinished() const {
    for (Process* p : allProcesses) {
        if (!p->isFinished()) return false;
    }
    return true;
}

void MultilevelQueue::run() {
    // Marcamos un valor "no admitido" usando remainingTime == burstTime
    // como bandera implícita (un proceso admitido y luego ejecutado
    // parcialmente tendrá remainingTime < burstTime, salvo el caso
    // borde burstTime == 0, que no es válido en este dominio).

    admitArrivals(currentTime);

    while (!allFinished()) {
        QueueLevel* lvl = highestPriorityNonEmptyQueue();

        if (lvl == nullptr) {
            // No hay procesos listos: saltamos al próximo arribo
            double na = nextArrivalTime();
            if (na == std::numeric_limits<double>::infinity()) break; // no debería pasar
            currentTime = na;
            admitArrivals(currentTime);
            continue;
        }

        Process* p = lvl->peekNext();
        if (p == nullptr) {
            double na = nextArrivalTime();
            if (na == std::numeric_limits<double>::infinity()) break;
            currentTime = na;
            admitArrivals(currentTime);
            continue;
        }

        // Registrar tiempo de respuesta la primera vez que corre
        if (!p->started) {
            p->started = true;
            p->responseTime = currentTime - p->arrivalTime;
        }

        double slice = lvl->policy->timeSlice(p);

        // --- Expropiación entre niveles (multilevel preemption) ---
        // El esquema MLQ exige que una cola de mayor prioridad (menor levelId)
        // pueda interrumpir a una de menor prioridad en cuanto tenga un
        // proceso listo. Por eso, si `lvl` NO es la cola de mayor prioridad
        // global (es decir, existe al menos una cola por encima de ella en
        // `levels`), su ejecución no puede extenderse más allá de la próxima
        // llegada: esa llegada podría entrar a una cola superior y debe
        // expropiar al proceso actual de inmediato.
        //
        // Adicionalmente, si la política de la propia cola es expropiativa
        // (RR, STCF), tampoco debe correr más allá de la próxima llegada,
        // para poder reevaluar la selección dentro de la misma cola.
        bool existsHigherLevel = (&(*levels.begin()) != lvl);
        bool mustCapAtNextArrival = lvl->policy->isPreemptive() || existsHigherLevel;

        double na = nextArrivalTime();
        if (mustCapAtNextArrival && na < currentTime + slice) {
            slice = na - currentTime;
        }

        // Ejecutar
        currentTime += slice;
        p->remainingTime -= slice;
        if (p->remainingTime < 1e-9) p->remainingTime = 0.0;

        // Admitir procesos que hayan llegado durante esta ejecución
        admitArrivals(currentTime);

        if (p->isFinished()) {
            p->finish(currentTime);
            lvl->remove(p);
            finishOrder.push_back(p);
        } else {
            // El proceso no terminó: puede deberse a que agotó su quantum
            // (RR), a que fue expropiado dentro de su cola por un proceso
            // más corto (STCF), o a que fue expropiado por la llegada de un
            // proceso a una cola de mayor prioridad (expropiación entre
            // niveles). En cualquier caso vuelve al final de su misma cola;
            // será la propia política de esa cola (peekNext) la que decida,
            // en la siguiente iteración, si le corresponde continuar de
            // inmediato o esperar su turno.
            lvl->remove(p);
            lvl->addProcess(p);
        }
    }
}
