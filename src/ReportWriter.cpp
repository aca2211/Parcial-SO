#include "ReportWriter.h"
#include <fstream>
#include <stdexcept>
#include <iomanip>

void ReportWriter::write(const std::string& outputPath,
                          const std::string& sourceFileName,
                          const std::vector<Process*>& processes) {
    std::ofstream out(outputPath);
    if (!out.is_open()) {
        throw std::runtime_error("No se pudo crear el archivo de salida: " + outputPath);
    }

    out << "# archivo: " << sourceFileName << "\n";
    out << "# etiqueta; BT; AT; Q; Pr; WT; CT; RT; TAT\n";

    double sumWT = 0, sumCT = 0, sumRT = 0, sumTAT = 0;
    double maxCT = 0; // instante en que termina el ultimo proceso (fin de la simulacion)
    size_t n = processes.size();

    out << std::fixed << std::setprecision(1);

    for (Process* p : processes) {
        out << p->label << ";"
            << p->burstTime << "; "
            << p->arrivalTime << "; "
            << p->queue << "; "
            << p->priority << "; "
            << p->waitingTime << "; "
            << p->completionTime << "; "
            << p->responseTime << "; "
            << p->turnaroundTime << "\n";

        sumWT += p->waitingTime;
        sumCT += p->completionTime;
        sumRT += p->responseTime;
        sumTAT += p->turnaroundTime;
        if (p->completionTime > maxCT) maxCT = p->completionTime;
    }

    if (n > 0) {
        out << "# WT=" << (sumWT / n) << "; "
            << "CT=" << (sumCT / n) << "; "
            << "RT=" << (sumRT / n) << "; "
            << "TAT=" << (sumTAT / n) << ";\n";

        // --- Metrica adicional: Throughput ---
        // Numero de procesos completados por unidad de tiempo, medido
        // desde el inicio de la simulacion (t=0) hasta la finalizacion
        // del ultimo proceso (maxCT). Es una metrica complementaria a
        // las exigidas por el enunciado: mientras WT/CT/RT/TAT describen
        // la experiencia de cada proceso individual, el throughput
        // resume que tan eficientemente el planificador usa la CPU en
        // conjunto. No reemplaza ninguna metrica requerida, solo se
        // agrega como linea de comentario extra para no romper el
        // formato de salida especificado.
        if (maxCT > 0) {
            double throughput = static_cast<double>(n) / maxCT;
            out << "# Throughput=" << std::setprecision(3) << throughput
                << " procesos/unidad_tiempo;\n";
        }
    }

    out.close();
}
